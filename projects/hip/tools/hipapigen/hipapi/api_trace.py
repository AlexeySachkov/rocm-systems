# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""HIP API dispatch tables: spec loading and code generation.

The dispatch tables (HipDispatchTable, ...) hold a pointer to every HIP API
function; tools such as rocprofiler intercept the API through them. They are
ABI: slots are only ever appended, in "steps" (each step bumps the table's
STEP_VERSION). The table spec lists the slots of each table per step; the
signatures come from the HIP API spec.

Generates clr's hip_api_trace.hpp (versions, slot typedefs, table structs),
hip_api_trace_tables.inc (declarations of the hip:: implementations and the
functions that fill the tables) and hip_api_entry_points.inc (the exported
API functions, which call the tables).
"""

import os
import textwrap
from pathlib import Path

from . import spec
from .emit_header import COLUMNS, LICENSE, declarator, wrap_call

TOP_KEYS = {"api", "versions", "functions", "tables"}
TABLE_KEYS = {"doc", "version", "major", "entry_points", "steps"}
SLOT_KEYS = {"implementation", "implemented", "entry_point", "doc"}


class Slot:
    def __init__(
        self, name: str, step: int, opts: dict, fn: dict, impl_fn: dict | None
    ):
        self.name = name
        self.step = step
        self.doc = opts.get("doc")
        self.opts = opts
        self.implementation = (
            None
            if opts.get("implemented") is False
            else opts.get("implementation", name)
        )
        self.function = fn  # declares the slot type (the implementation's signature)
        self.impl_function = impl_fn
        # The exported function that calls the slot (tables with entry points).
        self.entry_point = opts.get("entry_point", name)
        self.entry_function: dict | None = None


class Table:
    def __init__(self, name: str, data: dict, slots: list[Slot]):
        self.name = name
        self.doc = data.get("doc")
        self.version = data["version"]
        self.major = int(data["major"])
        self.entry_points = bool(data.get("entry_points"))
        self.slots = slots
        self.step = max((s.step for s in slots), default=0)


def api_functions(api: dict) -> dict[str, dict]:
    """Exported (non-inline) functions of an API spec, by name."""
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


def function_resolver(path: Path, data: dict):
    """resolve(name, where) -> the function of a dispatch table spec's API.

    Functions come from the API spec and the dispatch table spec's own
    `functions`, and the per-thread default stream variants (`<api>_spt`) of
    the API functions marked `per_thread_stream`.
    """
    api = spec.load_spec(Path(path).parent / data["api"])
    known = api_functions(api)
    extra = data.get("functions") or {}
    for name, fn in extra.items():
        if name in known:
            raise spec.SpecError(f"{path}: function {name} is declared by the API spec")
        spec.validate_items([{"function": name, **fn}], Path(path).name)
    functions = {**known, **{n: {"function": n, **f} for n, f in extra.items()}}
    for fn in per_thread_stream_variants(api):
        functions[fn["function"]] = fn

    def resolve(name: str, where: str) -> dict:
        if name in functions:
            return functions[name]
        raise spec.SpecError(
            f"{where}: {name} is not declared by the API spec or in 'functions'"
        )

    return resolve


def load(path: Path) -> tuple[dict, list[Table]]:
    """Loads and validates a dispatch table spec."""
    path = Path(path)
    data = spec._load_yaml(path)
    bad = set(data) - TOP_KEYS
    if bad:
        raise spec.SpecError(f"{path}: unknown keys {sorted(bad)}")
    resolve = function_resolver(path, data)

    tables = []
    seen: set[str] = set()
    for tname, tdata in (data.get("tables") or {}).items():
        bad = set(tdata) - TABLE_KEYS
        if bad:
            raise spec.SpecError(f"{path}: table {tname}: unknown keys {sorted(bad)}")
        steps = tdata.get("steps") or {}
        numbers = sorted(int(s) for s in steps)
        if numbers != list(range(len(numbers))):
            raise spec.SpecError(f"{path}: table {tname}: steps must be 0, 1, 2, ...")
        slots = []
        for n in numbers:
            for name, opts in (steps.get(str(n)) or steps.get(n) or {}).items():
                where = f"{path.name}: {tname} step {n}"
                opts = opts or {}
                if set(opts) - SLOT_KEYS:
                    raise spec.SpecError(
                        f"{where}: {name}: unknown keys {sorted(set(opts) - SLOT_KEYS)}"
                    )
                if name in seen:
                    raise spec.SpecError(f"{where}: {name} is in a table twice")
                seen.add(name)
                impl = opts.get("implementation")
                impl_fn = None
                if opts.get("implemented") is not False:
                    impl_fn = resolve(impl or name, where)
                fn = impl_fn if impl_fn is not None else resolve(name, where)
                slots.append(Slot(name, n, opts, fn, impl_fn))
        table = Table(tname, tdata, slots)
        if "entry_points" in tdata and not isinstance(tdata["entry_points"], bool):
            raise spec.SpecError(
                f"{path}: table {tname}: entry_points must be true or false"
            )
        for s in slots:
            where = f"{path.name}: {tname}: {s.name}"
            if "entry_point" in (s.opts or {}) and not table.entry_points:
                raise spec.SpecError(
                    f"{where}: entry_point, but the table has no entry points"
                )
            if table.entry_points and s.implementation is not None:
                s.entry_function = resolve(s.entry_point, where)
                if _param_types(s.entry_function) != _param_types(s.function) or (
                    _return_type(s.entry_function) != _return_type(s.function)
                ):
                    raise spec.SpecError(
                        f"{where}: entry point {s.entry_point} does not have the slot's signature"
                    )
        tables.append(table)
    return data, tables


def _param_types(fn: dict) -> list[str]:
    return [p["type"] for p in spec.params_of(fn)]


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
        "",
    ]
    out += [
        "// Versions of the dispatch tables, named like the HSA runtime's:",
        "// - HIP_API_TABLE_*: the set of dispatch table structs;",
        "// - <table>_*: one dispatch table struct.",
        "// Slots are only ever appended; each step adds slots and bumps STEP_VERSION. A MAJOR_VERSION",
        "// change (ideally never) resets STEP_VERSION to zero.",
    ]
    versions = data.get("versions") or {}
    majors = [(f"{k}_MAJOR_VERSION", v["major"]) for k, v in versions.items()]
    majors += [(f"{t.version}_MAJOR_VERSION", t.major) for t in tables]
    steps = [(f"{k}_STEP_VERSION", v["step"]) for k, v in versions.items()]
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
        step = None
        out.append("  size_t size;")
        for s in t.slots:
            if s.step != step:
                if step is not None:
                    out.append("")
                out.append(f"  // {t.version}_STEP_VERSION == {s.step}")
                step = s.step
            if s.doc:
                out += [f"  // {line}" for line in _wrap(s.doc, COLUMNS - 5)]
            out.append(_member(f"t_{s.name}", f"{s.name}_fn"))
        out.append("};")
    return "\n".join(out) + "\n"


def _member(type_: str, name: str) -> str:
    line = f"  {type_} {name};"
    if len(line) <= COLUMNS:
        return line
    return f"  {type_}\n      {name};"


def _wrap(text: str, width: int) -> list[str]:
    return textwrap.wrap(text, width) or [""]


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

    Only for tables with `entry_points: true`, and implemented slots.
    TRY/CATCH/CATCHRET (defined by hip_table_interface.cpp) turn exceptions
    into the API's return value.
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
            if s.entry_function is None:
                continue
            fn = s.entry_function
            ret = _return_type(fn)
            args = ", ".join(p["name"] for p in spec.params_of(fn))
            call = f"  return hip::Get{t.name}()->{s.name}_fn("
            out.append("")
            out += wrap_call(
                f"HIP_PUBLIC_API {ret} {s.entry_point}(", _params(fn), ") {"
            )
            out.append("  TRY;")
            out += wrap_call(call, [a for a in args.split(", ") if a], ");")
            out.append("  CATCH;" if ret == "hipError_t" else f"  CATCHRET({ret});")
            out.append("}")
    return "\n".join(out) + "\n"


def relative_api_path(api_path: Path, spec_path: Path) -> str:
    """Path of the API spec relative to a dispatch table spec (for its `api` key)."""
    return os.path.relpath(api_path, spec_path.parent)
