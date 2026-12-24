# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""HIP API callback IDs: spec loading and generation of clr's hip_prof_str.h.

hip_prof_str.h holds what the HIP runtime's activity callbacks (roctracer and
the tools built on it) need for each traced API: its ID (hip_api_id_t, ABI
for the tools), its name, a struct of its arguments (hip_api_data_t), the
macro that fills the struct (INIT_<api>_CB_ARGS_DATA, expanded in the
implementation, which names its parameters like the spec), and printers.

The ID spec (api/profiling/hip_api_ids.yaml) maps IDs to APIs; signatures
come from the dispatch table spec and the API spec it uses.
"""

import re
from pathlib import Path

from . import api_trace, spec

TOP_KEYS = {"dispatch", "ids", "no_id"}
# Arguments of these enum types are declared with `enum` in hip_api_data_t.
ENUM_ARG_TYPES = {
    "hipLimit_t",
    "hipFlushGPUDirectRDMAWritesTarget",
    "hipFlushGPUDirectRDMAWritesScope",
}


class Api:
    def __init__(self, name: str, api_id: int, fn: dict, aliases: dict[str, str]):
        self.name = name
        self.id = api_id
        # [(type, name)], with types normalized as hip_prof_str.h spells them.
        self.args = [
            (_arg_type(p["type"], aliases), p["name"]) for p in spec.params_of(fn)
        ]


def type_aliases(api: dict) -> dict[str, str]:
    """Macros that rename a type (`#define hipKernelNodeAttrID hipLaunchAttributeID`).

    hip_prof_str.h spells argument types with the macros expanded.
    """
    aliases = {}
    for item, _ in spec.iter_items(api["items"]):
        value = str(item.get("value", ""))
        if (
            "define" in item
            and "params" not in item
            and re.fullmatch(r"[A-Za-z_]\w*", value)
        ):
            aliases[item["define"]] = value
    return aliases


def load(path: Path) -> tuple[list[Api], list[int], list[str]]:
    """Returns (APIs with an ID, reserved IDs, APIs without an ID)."""
    path = Path(path)
    data = spec._load_yaml(path)
    bad = set(data) - TOP_KEYS
    if bad:
        raise spec.SpecError(f"{path}: unknown keys {sorted(bad)}")
    dispatch_path = path.parent / data["dispatch"]
    dispatch = spec._load_yaml(dispatch_path)
    resolve = api_trace.function_resolver(dispatch_path, dispatch)
    aliases = type_aliases(spec.load_spec(dispatch_path.parent / dispatch["api"]))
    ids = {int(k): v for k, v in (data.get("ids") or {}).items()}
    if sorted(ids) != list(range(1, len(ids) + 1)):
        raise spec.SpecError(f"{path}: ids must be 1, 2, 3, ...")
    apis, reserved, seen = [], [], set()
    for api_id in sorted(ids):
        name = ids[api_id]
        if name is None:
            reserved.append(api_id)
            continue
        if name in seen:
            raise spec.SpecError(f"{path}: {name} has two IDs")
        seen.add(name)
        fn = resolve(name, f"{path.name}: id {api_id}")
        apis.append(Api(name, api_id, fn, aliases))
    no_id = list(data.get("no_id") or [])
    both = seen & set(no_id)
    if both:
        raise spec.SpecError(f"{path}: {sorted(both)} have an ID and are in no_id")
    return apis, reserved, no_id


def _arg_type(type_: str, aliases: dict[str, str]) -> str:
    """A parameter type as hip_prof_str.h spells it (no enum/struct, `T*`)."""
    t = " ".join(type_.split())
    t = re.sub(r"\b\w+\b", lambda m: aliases.get(m.group(0), m.group(0)), t)
    t = re.sub(r"\s*(\*+)\s*", r"\1 ", t).strip()
    t = re.sub(r"\b(enum|struct) ", "", t)
    t = re.sub(r"uint32_t", "unsigned int", t)
    return re.sub(r"^unsigned$", "unsigned int", t)


def _pointee(arg_type: str) -> str:
    """The type of the `__val` copy of a pointer argument, or "" for none."""
    m = re.match(r"(.*)\*$", arg_type)
    if not m:
        return ""
    ptr_type = m.group(1)
    if not re.match(r"(.*)\*\*$", arg_type):
        ptr_type = re.sub(r"const ", "", ptr_type)
    return "" if ptr_type == "void" else ptr_type


def generate(
    apis: list[Api], reserved: list[int], no_id: list[str], spec_name: str
) -> str:
    out: list[str] = []
    w = out.append
    by_name = sorted(apis, key=lambda a: a.name)
    w("/*\n * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.\n *\n")
    w(" * SPDX-License-Identifier: MIT\n */\n")
    w("// WARNING: This file is generated from the HIP API callback ID spec\n")
    w(f"// ({spec_name}).\n")
    w(
        "// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.\n\n"
    )
    w("#ifndef _HIP_PROF_STR_H\n#define _HIP_PROF_STR_H\n#define HIP_PROF_VER 1\n")
    w("\n#include <hip/hip_runtime_api.h>\n")
    w("#include <hip/hip_deprecated.h>\n")
    w('#include "amd_hip_gl_interop.h"\n')

    # Callback IDs
    w("\n// HIP API callbacks ID enumeration\n")
    w("enum hip_api_id_t {\n  HIP_API_ID_NONE = 0,\n  HIP_API_ID_FIRST = 1,\n")
    entries = [(a.id, f"HIP_API_ID_{a.name}") for a in apis]
    entries += [(r, f"HIP_API_ID_RESERVED_{r}") for r in reserved]
    for api_id, enumerator in sorted(entries):
        w(f"  {enumerator} = {api_id},\n")
    w(f"  HIP_API_ID_LAST = {max(i for i, _ in entries)},\n\n\n")
    for name in sorted(no_id):
        w(f"  HIP_API_ID_{name} = HIP_API_ID_NONE,\n")
    w("};\n")

    # Name by ID
    w("\n// Return the HIP API string for a given callback ID\n")
    w("static inline const char* hip_api_name(const uint32_t id) {\n  switch(id) {\n")
    for a in by_name:
        w(f'    case HIP_API_ID_{a.name}: return "{a.name}";\n')
    w('  };\n  return "unknown";\n};\n')

    # ID by name
    w("\n#include <string.h>\n")
    w("// Return the HIP API callback ID for a given name\n")
    w("static inline uint32_t hipApiIdByName(const char* name) {\n")
    for a in by_name:
        w(f'  if (strcmp("{a.name}", name) == 0) return HIP_API_ID_{a.name};\n')
    w("  return HIP_API_ID_NONE;\n}\n")

    # Arguments
    w("\n// HIP API callbacks data structures\n")
    w(
        "typedef struct hip_api_data_s {\n  uint64_t correlation_id;\n  uint32_t phase;\n  union {\n"
    )
    for a in by_name:
        if not a.args:
            continue
        w("    struct {\n")
        for arg_type, arg_name in a.args:
            ptr_type = _pointee(arg_type)
            if arg_type in ENUM_ARG_TYPES:
                arg_type = "enum " + arg_type
            w(f"      {arg_type} {arg_name};\n")
            if ptr_type:
                w(f"      {ptr_type} {arg_name}__val;\n")
        w(f"    }} {a.name};\n")
    w("  } args;\n  uint64_t *phase_data;\n} hip_api_data_t;\n")

    # Filling the arguments in the implementation, whose parameters are named
    # like the spec's.
    w("\n// HIP API callbacks args data filling macros\n")
    for a in by_name:
        w(f"// {a.name}{a.args!r}\n")
        w(f"#define INIT_{a.name}_CB_ARGS_DATA(cb_data) {{ \\\n")
        for arg_type, arg_name in a.args:
            field = f"cb_data.args.{a.name}.{arg_name}"
            if arg_type == "const char*":
                w(f"  {field} = ({arg_name}) ? strdup({arg_name}) : NULL; \\\n")
            else:
                w(f"  {field} = ({arg_type}){arg_name}; \\\n")
        w("};\n")
    w(
        "#define INIT_CB_ARGS_DATA(cb_id, cb_data) INIT_##cb_id##_CB_ARGS_DATA(cb_data)\n"
    )
    w("\n// Macros for non-public API primitives\n")
    for name in sorted(no_id):
        w(f"// {name}()\n#define INIT_{name}_CB_ARGS_DATA(cb_data) {{}};\n")
    w("\n#define INIT_NONE_CB_ARGS_DATA(cb_data) {};\n")

    w("\n#if HIP_PROF_HIP_API_STRING\n")
    w("// HIP API args filling helper\n")
    w("static inline void hipApiArgsInit(hip_api_id_t id, hip_api_data_t* data) {\n")
    w("  switch (id) {\n")
    for a in by_name:
        w(f"// {a.name}{a.args!r}\n")
        w(f"    case HIP_API_ID_{a.name}:\n")
        for arg_type, arg_name in a.args:
            var = f"data->args.{a.name}.{arg_name}"
            if arg_type == "char*":
                w(f"      {var} = ({var}) ? strdup({var}) : NULL;\n")
            elif _pointee(arg_type):
                w(f"      if ({var}) {var}__val = *({var});\n")
        w("      break;\n")
    w("    default: break;\n  };\n}\n")

    w("\n#include <sstream>\n#include <string>\n")
    w("// HIP API string method, method name and parameters\n")
    w(
        "static inline const char* hipApiString(hip_api_id_t id, const hip_api_data_t* data) {\n"
    )
    w("  std::ostringstream oss;\n  switch (id) {\n")
    for a in by_name:
        w(f"    case HIP_API_ID_{a.name}:\n")
        w(f'      oss << "{a.name}(";\n')
        for ind, (arg_type, arg_name) in enumerate(a.args):
            ptr_type = _pointee(arg_type)
            var = f"data->args.{a.name}.{arg_name}"
            delim = "" if ind == 0 else ", "
            stream = f'oss << "{delim}{arg_name}='
            w("      ")
            if ptr_type:
                w(f'if ({var} == NULL) {stream}NULL";\n      else {{ ')
                cast = "(void*)" if _pointee(ptr_type) else ""
                w(
                    f'{stream}"; roctracer::hip_support::detail::operator<<(oss, {cast}{var}__val); }}\n'
                )
            else:
                w(
                    f'{stream}"; roctracer::hip_support::detail::operator<<(oss, {var});\n'
                )
        w('      oss << ")";\n    break;\n')
    w('    default: oss << "unknown";\n  };\n  return strdup(oss.str().c_str());\n}\n')
    w("#endif  // HIP_PROF_HIP_API_STRING\n")
    w("#endif  // _HIP_PROF_STR_H\n")
    return "".join(out)
