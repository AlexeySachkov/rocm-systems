# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""rocprofiler-sdk's HIP API files, from the dispatch tables.

rocprofiler-sdk traces the HIP API through the dispatch tables, and has a
definition per slot: an API ID (rocprofiler_hip_{runtime,compiler}_api_id_t,
the slot's index), a struct of its arguments (rocprofiler_hip_api_args_t),
an enum label, the per-API tracing definition (HIP_API_INFO_DEFINITION_*) and
an ABI check of the slot's offset. All are generated here, in slot order;
rocprofiler-sdk is built from the same specs as the runtime, so nothing is
versioned (no HIP_*_API_TABLE_STEP_VERSION guards).

The installed headers are checked in; the sources are generated into
rocprofiler-sdk's build tree. Neither is clang-formatted: rocprofiler-sdk's CI
runs clang-format on all of its sources, so they turn it off.
"""

import re

from . import spec
from .api_trace import Table
from .emit_header import declarator

# Dispatch table -> (enum infix, rocprofiler table ID, args member comment).
TABLES = {
    "HipCompilerDispatchTable": (
        "COMPILER",
        "ROCPROFILER_HIP_TABLE_ID_Compiler",
        "compiler",
    ),
    "HipDispatchTable": ("RUNTIME", "ROCPROFILER_HIP_TABLE_ID_Runtime", "runtime"),
}

BANNER = """\
// WARNING: This file is generated from the HIP API specs
// (projects/hip/api/dispatch/hip_api_trace.yaml and the API spec).
// Do not edit it by hand: edit the specs and run projects/hip/tools/hipapigen/hipapigen.py."""

LICENSE = """\
// MIT License
//
// Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
//
// SPDX-License-Identifier: MIT"""


def _unformatted(lines: list[str]) -> str:
    """A generated file, clang-format turned off past its banner."""
    return (
        "\n".join(
            [LICENSE, "", BANNER, "", "// clang-format off"]
            + lines
            + ["// clang-format on"]
        )
        + "\n"
    )


def _tables(tables: list[Table]) -> list[Table]:
    by_name = {t.name: t for t in tables}
    return [by_name[name] for name in TABLES if name in by_name]


def _enum(table: Table, slot_name: str) -> str:
    return f"ROCPROFILER_HIP_{TABLES[table.name][0]}_API_ID_{slot_name}"


def _note(slot) -> str:
    if slot.empty:
        return "  ///< phased out"
    if slot.function.get("deprecated"):
        return "  ///< deprecated"
    return ""


def api_id_header(table: Table) -> str:
    """runtime_api_id.h or compiler_api_id.h: the API IDs, slot indices."""
    kind = TABLES[table.name][0].lower()
    title = "runtime" if kind == "runtime" else "Compiler"
    out = [
        "",
        "#pragma once",
        "",
        "/**",
        f" * @brief ROCProfiler enumeration of HIP {title} API tracing operations",
        " */",
        f"typedef enum rocprofiler_hip_{kind}_api_id_t  // NOLINT(performance-enum-size)",
        "{",
        f"    {_enum(table, 'NONE')} = -1,",
    ]
    for i, s in enumerate(table.slots):
        value = " = 0" if i == 0 else ""
        out.append(f"    {_enum(table, s.name)}{value},{_note(s)}")
    out += [f"    {_enum(table, 'LAST')},", f"}} rocprofiler_hip_{kind}_api_id_t;"]
    return _unformatted(out)


_TOP_CONST = re.compile(r"^const\s+(\w+)$|^(.*\*)\s*const$")


def _arg_type(type_: str) -> str:
    """The type of an argument's member.

    A top-level const is dropped (the structs are assigned), and dim3 by value
    is replaced, as it has a non-trivial destructor.
    """
    type_ = type_.strip()
    m = _TOP_CONST.match(type_)
    if m:
        type_ = (m.group(1) or m.group(2)).strip()
    return "rocprofiler_dim3_t" if type_ == "dim3" else type_


def api_args_header(tables: list[Table]) -> str:
    """api_args.h: the union of the argument structs of every API."""
    out = ["", API_ARGS_PROLOGUE]
    for table in _tables(tables):
        out += ["", f"    // {TABLES[table.name][2]}"]
        for s in table.slots:
            params = spec.params_of(s.function)
            out.append("    struct")
            out.append("    {")
            if not params:
                out.append("        rocprofiler_hip_api_no_args no_args;")
            for p in params:
                out.append(f"        {declarator(_arg_type(p['type']), p['name'])};")
            out.append(f"    }} {s.name};")
    out += ["} rocprofiler_hip_api_args_t;", "", "ROCPROFILER_EXTERN_C_FINI"]
    return _unformatted(out)


API_ARGS_PROLOGUE = """\
#pragma once

#include <rocprofiler-sdk/defines.h>
#include <rocprofiler-sdk/fwd.h>

#include <hip/hip_runtime.h>
#include <hip/hip_runtime_api.h>
#include <hip/hip_version.h>
// must be included after
#include <hip/hip_deprecated.h>

#include <hip/amd_detail/amd_hip_gl_interop.h>
#include <hip/amd_detail/hip_api_trace.hpp>

#include <stdint.h>

ROCPROFILER_EXTERN_C_INIT

// Empty struct has a size of 0 in C but size of 1 in C++.
// This struct is added to the union members which represent
// functions with no arguments to ensure ABI compatibility
typedef struct rocprofiler_hip_api_no_args
{
    char empty;
} rocprofiler_hip_api_no_args;

typedef union rocprofiler_hip_api_retval_t
{
#ifdef __cplusplus
    rocprofiler_hip_api_retval_t()  = default;
    ~rocprofiler_hip_api_retval_t() = default;
#endif

    uint64_t             uint64_t_retval;
    int                  int_retval;
    const char*          const_charp_retval;
    hipError_t           hipError_t_retval;
    hipChannelFormatDesc hipChannelFormatDesc_retval;
    void**               voidpp_retval;
} rocprofiler_hip_api_retval_t;

// NOTE: dim3 value arguments replaced with rocprofiler_dim3_t because dim3 has a non-trivial
// destructor
typedef union rocprofiler_hip_api_args_t
{
#ifdef __cplusplus
    rocprofiler_hip_api_args_t()  = default;
    ~rocprofiler_hip_api_args_t() = default;
#endif"""


def enum_string_header(tables: list[Table]) -> str:
    """The enum labels of the HIP API IDs, included by cxx/enum_string.hpp."""
    out = ["", "// Included by rocprofiler-sdk/cxx/enum_string.hpp."]
    for table in _tables(tables):
        kind = TABLES[table.name][0].lower()
        out += [
            "",
            f"// rocprofiler_hip_{kind}_api_id_t",
            f"ROCPROFILER_ENUM_INFO(rocprofiler_hip_{kind}_api_id_t,",
            "                      0,",
            f"                      {_enum(table, 'LAST')},",
            "                      false,",
            "                      is_operation)",
        ]
        out += [f"ROCPROFILER_ENUM_LABEL({_enum(table, s.name)});" for s in table.slots]
        out += ["", f"static_assert({_enum(table, 'LAST')} == {len(table.slots)});"]
    return _unformatted(out)


def api_info_source(tables: list[Table]) -> str:
    """The tracing definition of every API, included by hip.def.cpp."""
    out = ["", "// Included by lib/rocprofiler-sdk/hip/hip.def.cpp."]
    for table in _tables(tables):
        table_id = TABLES[table.name][1]
        for s in table.slots:
            names = [p["name"] for p in spec.params_of(s.function)]
            head = f"{table_id}, {_enum(table, s.name)}, {s.name}, {s.name}_fn"
            if names:
                out.append(f"HIP_API_INFO_DEFINITION_V({head}, {', '.join(names)})")
            else:
                out.append(f"HIP_API_INFO_DEFINITION_0({head})")
    return _unformatted(out)


def abi_source(tables: list[Table]) -> str:
    """The ABI checks of every slot, included by abi.cpp."""
    out = ["", "// Included by lib/rocprofiler-sdk/hip/abi.cpp."]
    for table in _tables(tables):
        out += [""]
        out.append(
            f"static_assert({table.version}_MAJOR_VERSION == 0, "
            f'"Major version updated for {table.name}");'
        )
        for i, s in enumerate(table.slots):
            out.append(f"ROCP_SDK_ENFORCE_ABI(::{table.name}, {s.name}_fn, {i})")
        out.append(
            f"ROCP_SDK_ENFORCE_ABI_VERSIONING(::{table.name}, {len(table.slots)})"
        )
    return _unformatted(out)
