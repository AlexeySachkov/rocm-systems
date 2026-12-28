# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""HIP API dispatch tables: spec loading and code generation.

The dispatch tables (HipDispatchTable, ...) hold a pointer to every HIP API
function; tools such as rocprofiler intercept the API through them. They are
ABI: slots are only ever appended. The dispatch table file lists the slots of
each table, in order; the signatures come from the HIP API spec.

Generates clr's hip_api_trace.hpp (version macros, slot typedefs, table
structs), hip_api_trace_tables.inc (declarations of the hip::
implementations and the functions that fill the tables) and
hip_api_entry_points.inc (the exported API functions, which call the tables).
"""

import os
from dataclasses import dataclass
from pathlib import Path

from . import spec
from .emit_header import COLUMNS, LICENSE, declarator, wrap_call

SLOT_KEYS = {"implementation", "empty"}
# The API spec, relative to the dispatch table file.
DEFAULT_API = Path("..") / "hip_runtime_api.yaml"
# HipToolsDispatchTable, whose slots are not HIP API functions, is written by
# hand in this header, which the generated one includes.
EXTRA_HEADER = "hip/amd_detail/hip_api_trace_extra.hpp"


@dataclass(frozen=True)
class TableInfo:
    version: str  # prefix of the version macros
    doc: str
    # The last step version the tables had. Tools built from the same specs
    # need no versioning: the macros are frozen, for compatibility
    # (hip_api_trace.hpp is public).
    step: int
    # The HIP runtime exports a function per (non-empty) slot that calls it.
    entry_points: bool


TABLES = {
    "HipCompilerDispatchTable": TableInfo(
        "HIP_COMPILER_API_TABLE", "HIP Compiler dispatch table", 0, entry_points=True
    ),
    "HipDispatchTable": TableInfo(
        "HIP_RUNTIME_API_TABLE", "HIP API dispatch table", 46, entry_points=True
    ),
}
# The versions of the set of dispatch table structs, from the hand-written
# header, which never changed them. No table and no tool uses them: they are
# only kept for compatibility.
LEGACY_VERSIONS = ("HIP_API_TABLE",)


class Slot:
    def __init__(self, name: str, opts: dict, fn: dict | None, impl_fn: dict | None):
        self.name = name
        self.empty = bool(opts.get("empty"))
        # The function that fills the slot; in tables with entry points, the
        # exported function that calls it is named after it too.
        self.implementation = None if self.empty else opts.get("implementation", name)
        # Declares the slot type (the implementation's signature; for an empty
        # slot, its phased-out function's).
        self.function = fn
        self.impl_function = impl_fn


class Table:
    def __init__(self, name: str, slots: list[Slot]):
        info = TABLES[name]
        self.name = name
        self.doc = info.doc
        self.version = info.version
        self.major = 0
        self.step = info.step
        self.entry_points = info.entry_points
        self.slots = slots


def api_functions(api: dict) -> dict[str, dict]:
    """Non-inline functions of an API spec, by name (phased-out ones too)."""
    out: dict[str, dict] = {}
    for item, _ in spec.iter_items(api["items"]):
        if "function" not in item or "body" in item:
            continue
        out.setdefault(item["function"], item)
    return out


def per_thread_stream_variants(api: dict) -> list[dict]:
    """The `<api>_spt` functions of the API functions marked `per_thread_stream`.

    A variant is its API with the per-thread default stream: same parameters
    and defaults, except that a stream that defaults to the legacy default
    stream defaults to hipStreamPerThread. It is exported in the version that
    `per_thread_stream` gives (`export`).
    """
    out = []
    for item, _ in spec.iter_items(api["items"]):
        pts = item.get("per_thread_stream")
        if not pts:
            continue
        params = {}
        for name, p in (item.get("params") or {}).items():
            p = dict(p)
            if p["type"] == "hipStream_t" and "default" in p:
                p["default"] = "hipStreamPerThread"
            params[name] = p
        variant = {
            k: v
            for k, v in item.items()
            if k in ("return_type", "deprecated", "attributes")
        }
        if isinstance(pts, dict) and "export" in pts:
            variant["export"] = pts["export"]
        out.append({"function": item["function"] + "_spt", **variant, "params": params})
    return out


def phased_out_functions(api: dict) -> set[str]:
    """The functions of the `phased_out` files of an API spec."""
    return {
        it["function"]
        for f in api["files"]
        if f["phased_out"]
        for it, _ in spec.iter_items([f["item"]])
        if "function" in it
    }


def function_resolver(api: dict):
    """resolve(name, where) -> the function of an API spec named `name`.

    The functions of the API spec, and the per-thread default stream variants
    (`<api>_spt`) of those marked `per_thread_stream`.
    """
    functions = api_functions(api)
    for fn in per_thread_stream_variants(api):
        functions[fn["function"]] = fn

    def resolve(name: str, where: str) -> dict:
        if name in functions:
            return functions[name]
        raise spec.SpecError(f"{where}: {name} is not a function of the API spec")

    return resolve


def load(path: Path, api_path: Path | None = None) -> tuple[dict, list[Table]]:
    """Loads and validates a dispatch table file.

    Returns ({"api": the API spec path}, tables).
    """
    path = Path(path)
    api_path = Path(api_path) if api_path else path.parent / DEFAULT_API
    data = spec._load_yaml(path)
    if not isinstance(data, dict):
        raise spec.SpecError(f"{path}: expected a mapping of table names to slot lists")
    bad = set(data) - set(TABLES)
    if bad:
        raise spec.SpecError(
            f"{path}: unknown tables {sorted(bad)}; known: {sorted(TABLES)}"
        )
    api = spec.load_spec(api_path)
    resolve = function_resolver(api)
    phased_out = phased_out_functions(api)

    tables = []
    seen: set[str] = set()
    for tname, entries in data.items():
        if not isinstance(entries, list):
            raise spec.SpecError(f"{path}: {tname}: expected a list of slots")
        slots = []
        for entry in entries:
            if isinstance(entry, str):
                name, opts = entry, {}
            elif isinstance(entry, dict) and len(entry) == 1:
                ((name, opts),) = entry.items()
                opts = opts or {}
            else:
                raise spec.SpecError(f"{path}: {tname}: bad slot {entry!r}")
            where = f"{path.name}: {tname}: {name}"
            bad = set(opts) - SLOT_KEYS
            if bad:
                raise spec.SpecError(f"{where}: unknown keys {sorted(bad)}")
            if "empty" in opts and (opts["empty"] is not True or len(opts) > 1):
                raise spec.SpecError(f"{where}: empty is `true`, alone")
            if name in seen:
                raise spec.SpecError(f"{where}: in a table twice")
            seen.add(name)
            if opts.get("empty"):
                # The slot of a phased-out API: its type, but no implementation.
                fn = resolve(name, where)
                if name not in phased_out:
                    raise spec.SpecError(
                        f"{where}: an empty slot is a phased-out API's"
                    )
                slots.append(Slot(name, opts, fn, None))
                continue
            impl_fn = resolve(opts.get("implementation", name), where)
            slots.append(Slot(name, opts, impl_fn, impl_fn))
        tables.append(Table(tname, slots))
    return {"api": os.path.relpath(api_path, path.parent)}, tables


# ----------------------------------------------------------------------------
# Generation
# ----------------------------------------------------------------------------


def _params(fn: dict) -> list[str]:
    # Function pointer types and declarations of the implementations have no
    # default arguments.
    return [declarator(p["type"], p["name"]) for p in spec.params_of(fn)] or ["void"]


def _return_type(fn: dict) -> str:
    return fn.get("return_type", "hipError_t")


def _banner(spec_name: str) -> str:
    return (
        "// WARNING: This file is generated from the HIP API dispatch table spec\n"
        f"// ({spec_name}).\n"
        "// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py."
    )


def generate_header(data: dict, tables: list[Table], spec_name: str) -> str:
    out = [
        LICENSE,
        "",
        _banner(spec_name),
        "",
        "#pragma once",
        "",
        "#include <hip/hip_runtime.h>",
        "// The slots that are not HIP API functions, and HipToolsDispatchTable.",
        f"#include <{EXTRA_HEADER}>",
        "",
    ]
    out += [
        "// Versions of the dispatch tables, named like the HSA runtime's. They are frozen: tools",
        "// built from the HIP API specs need no versioning, and check a slot's offset against the",
        "// table's size at run time. Kept for compatibility.",
    ]
    majors = [(f"{k}_MAJOR_VERSION", 0) for k in LEGACY_VERSIONS]
    majors += [(f"{t.version}_MAJOR_VERSION", t.major) for t in tables]
    steps = [(f"{k}_STEP_VERSION", 0) for k in LEGACY_VERSIONS]
    steps += [(f"{t.version}_STEP_VERSION", t.step) for t in tables]
    out += [f"#define {name} {value}" for name, value in majors]
    out.append("")
    out += [f"#define {name} {value}" for name, value in steps]
    for t in tables:
        out += ["", f"// Types of the {t.name} slots"]
        for s in t.slots:
            head = f"typedef {_return_type(s.function)} (*t_{s.name})("
            out += wrap_call(head, _params(s.function), ");")
    for t in tables:
        out += ["", f"// {t.doc}" if t.doc else f"// {t.name}", f"struct {t.name} {{"]
        out.append("  size_t size;")
        for s in t.slots:
            out.append(_member(f"t_{s.name}", f"{s.name}_fn"))
        out.append("};")
    return "\n".join(out) + "\n"


def _member(type_: str, name: str) -> str:
    line = f"  {type_} {name};"
    if len(line) <= COLUMNS:
        return line
    return f"  {type_}\n      {name};"


def generate_source(data: dict, tables: list[Table], spec_name: str) -> str:
    out = [LICENSE, "", _banner(spec_name), ""]
    out += [
        "// Included by hip_api_trace.cpp: declarations of the hip:: implementations of the HIP API",
        "// and the functions that fill the dispatch tables.",
        "",
        "namespace hip {",
    ]
    declared: set[str] = set()
    for t in tables:
        for s in t.slots:
            if s.implementation is None or s.implementation in declared:
                continue
            declared.add(s.implementation)
            head = f"{_return_type(s.impl_function)} {s.implementation}("
            out += wrap_call(head, _params(s.impl_function), ");")
    out += ["", "namespace {"]
    for t in tables:
        var = "table"
        out += [
            f"void UpdateDispatchTable({t.name}* {var}) {{",
            f"  {var}->size = sizeof({t.name});",
        ]
        for s in t.slots:
            value = f"hip::{s.implementation}" if s.implementation else "nullptr"
            line = f"  {var}->{s.name}_fn = {value};"
            if len(line) > COLUMNS:
                line = f"  {var}->{s.name}_fn =\n      {value};"
            out.append(line)
        out += ["}", ""]
    out += ["}  // namespace", "}  // namespace hip"]
    return "\n".join(out) + "\n"


def generate_entry_points(data: dict, tables: list[Table], spec_name: str) -> str:
    """The exported functions of the HIP API: each calls its dispatch table slot.

    For the non-empty slots of the tables with entry points; the function is
    named after the slot's implementation (hipChooseDeviceR0600 calls the
    hipChooseDevice slot). TRY/CATCH/CATCHRET (defined by
    hip_table_interface.cpp) turn exceptions into the API's return value.
    """
    out = [LICENSE, "", _banner(spec_name), ""]
    out += [
        "// Included by hip_table_interface.cpp: the exported HIP API functions, each calling its",
        "// dispatch table slot.",
    ]
    for t in tables:
        if not t.entry_points:
            continue
        out += ["", f"// {t.name}"]
        for s in t.slots:
            if s.implementation is None:
                continue
            fn = s.impl_function
            ret = _return_type(fn)
            args = [p["name"] for p in spec.params_of(fn)]
            out.append("")
            out += wrap_call(
                f"HIP_PUBLIC_API {ret} {s.implementation}(", _params(fn), ") {"
            )
            out.append("  TRY;")
            out += wrap_call(f"  return hip::Get{t.name}()->{s.name}_fn(", args, ");")
            out.append("  CATCH;" if ret == "hipError_t" else f"  CATCHRET({ret});")
            out.append("}")
    return "\n".join(out) + "\n"


def relative_api_path(api_path: Path, spec_path: Path) -> str:
    """Path of the API spec relative to a dispatch table spec (for its `api` key)."""
    return os.path.relpath(api_path, spec_path.parent)
