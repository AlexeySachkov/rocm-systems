# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Symbols exported by the HIP runtime: the version script.

Every function of the HIP API is exported by the HIP runtime (libamdhip64),
in the symbol version that its spec gives (`export: hip_6.2`), but the
phased-out ones (`phased_out` files), which the runtime no longer has; so is
the per-thread default stream variant of an API (`per_thread_stream:
{export: ...}`). The symbols the runtime exports besides the API (debugger hooks,
C++ overloads, ...) are listed by clr, by version, in an extra file.

The hip_<major>.<minor> versions form a chain, in order, each inheriting the
previous one; another version (in the extra file) names its parent. This
generates the GNU ld version script of the library (hip_hcc.map, in clr's
build tree).
Every entry point of the dispatch tables must be exported.
"""

import fnmatch
import re
from pathlib import Path

from . import api_trace, spec

EXTRA_KEYS = {"versions"}
VERSION_KEYS = {"parent", "symbols", "cxx"}
_CHAIN_RE = re.compile(r"hip_(\d+)\.(\d+)")


class Version:
    def __init__(self, name: str):
        self.name = name
        self.parent: str | None = None
        self.symbols: list[str] = []
        self.cxx: list[str] = []  # extern "C++" patterns


def load(dispatch_path: Path, extra_path: Path) -> list[Version]:
    """The symbol versions, in order, from the specs and clr's extra exports."""
    dispatch_path = Path(dispatch_path)
    data, tables = api_trace.load(dispatch_path)
    api = spec.load_spec(dispatch_path.parent / data["api"])

    versions: dict[str, Version] = {}
    exported: dict[str, str] = {}

    def export(symbol: str, version, where: str, cxx: bool = False) -> None:
        if not isinstance(version, str) or not re.fullmatch(
            r"[A-Za-z_][\w.]*", version
        ):
            raise spec.SpecError(f"{where}: bad symbol version {version!r}")
        if exported.get(symbol, version) != version:
            raise spec.SpecError(
                f"{where}: {symbol} is exported by {exported[symbol]} and {version}"
            )
        if symbol in exported:
            return  # declared again under another condition
        exported[symbol] = version
        v = versions.setdefault(version, Version(version))
        (v.cxx if cxx else v.symbols).append(symbol)

    # The API: every function is exported, but the phased-out ones.
    api_name = Path(data["api"]).name
    phased_out = api_trace.phased_out_functions(api)
    missing = []
    for item, _ in spec.iter_items(api["items"]):
        if "function" not in item:
            continue
        if item["function"] in phased_out:
            if "export" in item:
                raise spec.SpecError(
                    f"{api_name}: {item['function']} is phased out: it has no `export`"
                )
            continue
        if "export" not in item:
            missing.append(item["function"])
            continue
        export(item["function"], item["export"], api_name)
    if missing:
        raise spec.SpecError(f"{api_name}: functions without `export`: {missing}")
    for fn in api_trace.per_thread_stream_variants(api):
        if "export" not in fn:
            raise spec.SpecError(
                f"{api_name}: {fn['function']} is not exported: per_thread_stream needs "
                "`export`"
            )
        export(fn["function"], fn["export"], api_name)

    # The symbols that are not API.
    extra_path = Path(extra_path)
    extra = spec._load_yaml(extra_path)
    bad = set(extra) - EXTRA_KEYS
    if bad:
        raise spec.SpecError(f"{extra_path}: unknown keys {sorted(bad)}")
    parents: dict[str, str] = {}
    for name, vdata in (extra.get("versions") or {}).items():
        vdata = vdata or {}
        bad = set(vdata) - VERSION_KEYS
        if bad:
            raise spec.SpecError(f"{extra_path}: {name}: unknown keys {sorted(bad)}")
        if ("parent" in vdata) == bool(_CHAIN_RE.fullmatch(name)):
            raise spec.SpecError(
                f"{extra_path}: {name}: a hip_<major>.<minor> version inherits the previous "
                "one; another names its parent"
            )
        if "parent" in vdata:
            parents[name] = vdata["parent"]
        versions.setdefault(name, Version(name))
        for symbol in vdata.get("symbols") or []:
            export(symbol, name, extra_path.name)
        for pattern in vdata.get("cxx") or []:
            export(pattern, name, extra_path.name, cxx=True)

    # The chain, and the other versions after their parents.
    chain = sorted(
        (v for v in versions if _CHAIN_RE.fullmatch(v)),
        key=lambda v: tuple(int(n) for n in _CHAIN_RE.fullmatch(v).groups()),
    )
    others = [v for v in versions if v not in chain]
    for v in others:
        if v not in parents:
            raise spec.SpecError(
                f"{v} is not a hip_<major>.<minor> version: give its parent in "
                f"{extra_path.name}"
            )
    ordered: list[Version] = []
    for i, name in enumerate(chain):
        versions[name].parent = chain[i - 1] if i else None
        ordered.append(versions[name])
        for other in others:
            if parents[other] == name:
                versions[other].parent = name
                ordered.append(versions[other])
    lost = [v for v in others if parents[v] not in chain]
    if lost:
        raise spec.SpecError(f"{extra_path}: parents are not versions: {lost}")

    # Every entry point (named after the slot's implementation) is exported: by
    # name, or by an extern "C++" pattern.
    patterns = [s for s in exported if "*" in s]
    missing = [
        s.implementation
        for t in tables
        if t.entry_points
        for s in t.slots
        if s.implementation is not None
        and s.implementation not in exported
        and not any(fnmatch.fnmatchcase(s.implementation, p) for p in patterns)
    ]
    if missing:
        raise spec.SpecError(f"entry points not exported: {missing}")
    return ordered


def generate_map(versions: list[Version], sources: str) -> str:
    """The GNU ld version script."""
    out = [
        "/* WARNING: This file is generated from the HIP API specs and the",
        f"   runtime's other exports ({sources}).",
        "   Do not edit it by hand: edit them and run",
        "   projects/hip/tools/hipapigen/hipapigen.py. */",
        "",
    ]
    for i, v in enumerate(versions):
        if i:
            out.append("")
        out += [f"{v.name} {{", "global:"]
        out += [f"    {s};" for s in v.symbols]
        if v.cxx:
            out.append('    extern "C++" {')
            out += [f"    {s};" for s in v.cxx]
            out.append("    };")
        out += ["local:", "    *;", "}" + (f" {v.parent}" if v.parent else "") + ";"]
    return "\n".join(out) + "\n"
