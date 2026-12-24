# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""rocm_hip trace probes: the configuration of shared/rocm-trace's generator.

clr's trace settings (hipamd/src/trace/rocm_trace_hip.yaml) are a
configuration of shared/rocm-trace/scripts/rocm_trace_gen.py without what the
specs say: the headers to parse, the tables to trace, levels, the strings
recorded whole (`uncapped`), and `not_recorded`, the outputs that the probes
do not record, by reason. This completes them from the dispatch table spec:
- out: the parameters with `dir: out` or `inout`, but those `not_recorded`
  (whose entries also apply to the per-thread default stream variants);
- strings: a `const char*` result, and the char* parameters marked `text`
  (outputs only if recorded).

The probes, generated from it with libclang, are checked in; check_probes()
tells from their description (.json) whether they are stale without it.
"""

import json
import re
from pathlib import Path

import yaml

from . import api_trace, spec

DERIVED_KEYS = ("out", "strings")
OUTPUT_DIRS = ("out", "inout")


class _SettingsLoader(yaml.SafeLoader):
    """Loads the settings with YAML's types (unlike a spec), rejecting repeated keys."""


_SettingsLoader.add_constructor(
    "tag:yaml.org,2002:map",
    lambda loader, node: dict(spec._construct_mapping(loader, node)),
)


def load(dispatch_path: Path, settings_path: Path) -> dict:
    """The complete rocm_trace_gen configuration."""
    settings_path = Path(settings_path)
    where = settings_path.name
    settings = yaml.load(settings_path.read_text(), Loader=_SettingsLoader)
    data, tables = api_trace.load(dispatch_path)
    by_table = {t.name: t for t in tables}
    traced = settings.get("tables") or []
    unknown = [t.get("name") for t in traced if t.get("name") not in by_table]
    if unknown:
        raise spec.SpecError(
            f"{where}: tables not in the dispatch table spec: {unknown}"
        )
    functions = {s.name: s.function for t in traced for s in by_table[t["name"]].slots}
    api = spec.load_spec(Path(dispatch_path).parent / data["api"])
    variants = {
        v["function"]: v["function"][: -len("_spt")]
        for v in api_trace.per_thread_stream_variants(api)
    }

    skipped = _not_recorded(settings.get("not_recorded"), functions, variants, where)
    apis = settings.get("apis") or {}
    for name, opts in apis.items():
        if name not in functions:
            raise spec.SpecError(f"{where}: apis: {name} is not traced")
        derived = [k for k in DERIVED_KEYS if k in (opts or {})]
        if derived:
            raise spec.SpecError(
                f"{where}: apis: {name}: {derived} come from the HIP API specs"
            )

    out_apis = {}
    for name in sorted(functions):
        fn = functions[name]
        skip = skipped.get(variants.get(name, name), set())
        entry = {}
        out = [
            p["name"]
            for p in spec.params_of(fn)
            if p.get("dir") in OUTPUT_DIRS and p["name"] not in skip
        ]
        strings = [
            p["name"]
            for p in spec.params_of(fn)
            if p.get("text") and (p.get("dir") not in OUTPUT_DIRS or p["name"] in out)
        ]
        if _is_const_char_ptr(fn.get("return_type", "")):
            strings.append("result")
        if out:
            entry["out"] = out
        if strings:
            entry["strings"] = strings
        entry.update(apis.get(name) or {})
        if entry:
            out_apis[name] = entry

    config = {k: v for k, v in settings.items() if k != "not_recorded"}
    config["apis"] = out_apis
    return config


def _not_recorded(
    data, functions: dict[str, dict], variants: dict[str, str], where: str
) -> dict[str, set[str]]:
    """{api: parameters} from `not_recorded: {reason: [api.param, ...]}`."""
    if not isinstance(data or {}, dict):
        raise spec.SpecError(f"{where}: not_recorded maps reasons to api.param lists")
    out: dict[str, set[str]] = {}
    for reason, entries in (data or {}).items():
        for entry in entries or []:
            m = re.fullmatch(r"(\w+)\.(\w+)", str(entry))
            if not m:
                raise spec.SpecError(
                    f"{where}: not_recorded: {entry!r} is not api.param"
                )
            api, param = m.groups()
            if api in variants:
                raise spec.SpecError(
                    f"{where}: not_recorded: {entry}: name {variants[api]}, which applies "
                    "to its per-thread variant too"
                )
            params = {p["name"]: p for p in spec.params_of(functions.get(api, {}))}
            if params.get(param, {}).get("dir") not in OUTPUT_DIRS:
                raise spec.SpecError(
                    f"{where}: not_recorded: {entry} is not an output of a traced API"
                )
            if param in out.setdefault(api, set()):
                raise spec.SpecError(f"{where}: not_recorded: {entry} is listed twice")
            out[api].add(param)
    return out


def _is_const_char_ptr(type_: str) -> bool:
    return re.fullmatch(r"const\s+char\s*\*", type_.strip()) is not None


def generate(config: dict, settings_name: str, spec_name: str) -> str:
    header = (
        "# WARNING: This file is generated from the HIP API specs\n"
        f"# ({spec_name}) and {settings_name}.\n"
        "# Do not edit it by hand: edit them and run projects/hip/tools/hipapigen/hipapigen.py.\n"
    )
    return header + yaml.safe_dump(
        config, sort_keys=False, default_flow_style=None, width=100
    )


STRING_ENCODINGS = ("String", "CountedString")


def check_probes(config: dict, probes_json: Path) -> list[str]:
    """The APIs whose out, strings or uncapped the probes (.json) do not record."""
    recorded: dict[str, dict[str, set[str]]] = {}
    for event in json.loads(Path(probes_json).read_text())["events"]:
        api = recorded.setdefault(
            event["api"], {"out": set(), "strings": set(), "uncapped": set()}
        )
        for f in event["fields"]:
            if f["role"] == "output":
                api["out"].add(f["param"])
            if f["encoding"] not in STRING_ENCODINGS:
                continue
            # A const char* argument is always a string.
            if not (f["role"] == "argument" and f["type"].startswith("const char")):
                api["strings"].add(f["param"])
            if not f.get("capped"):
                api["uncapped"].add(f["param"])
    stale = []
    for name, entry in config["apis"].items():
        got = recorded.get(name, {})
        for key in ("out", "strings", "uncapped"):
            if set(entry.get(key, [])) != got.get(key, set()):
                stale.append(name)
                break
    for name, got in recorded.items():
        if name not in config["apis"] and any(got.values()):
            stale.append(name)
    return sorted(stale)
