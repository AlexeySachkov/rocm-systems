# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Per-thread default stream variants: generation of clr's amd_hip_runtime_pt_api.h.

An API function marked `per_thread_stream` in the HIP API spec has a variant,
`<api>_spt`, that uses the per-thread default stream (hipStreamPerThread)
instead of the legacy default stream. The header declares the variants, and
maps each API to its variant when the application defines
HIP_API_PER_THREAD_DEFAULT_STREAM.
"""

from . import api_trace, spec
from .emit_header import LICENSE, deprecation_message, param_text, wrap_call

GUARD = "HIP_INCLUDE_HIP_HIP_RUNTIME_PT_API_H"
AMD_ONLY = "defined(__HIP_PLATFORM_AMD__) && !defined(__HIP_PLATFORM_NVIDIA__)"

PREAMBLE = """\
/// hipStreamPerThread implementation
#if defined(HIP_API_PER_THREAD_DEFAULT_STREAM)
#define __HIP_STREAM_PER_THREAD
#define __HIP_API_SPT(api) api##_spt
#else
#define __HIP_API_SPT(api) api
#endif"""


def _sections(api: dict) -> dict[str, str]:
    """API function name -> title of the doxygen group that documents it."""
    titles: dict[str, str] = {}
    out: dict[str, str] = {}

    def walk(items: list, title: str | None) -> None:
        for item in items:
            kind = spec.item_kind(item)
            if kind == "group":
                if item.get("title"):
                    titles[item["group"]] = item["title"]
                walk(item["items"], titles.get(item["group"], title))
            elif kind in ("if", "ifdef", "ifndef"):
                for branch in [
                    item["then"],
                    *(b["then"] for b in item.get("elifs", [])),
                ]:
                    walk(branch, title)
                walk(item.get("else") or [], title)
            elif kind == "function" and title:
                out.setdefault(item["function"], title)

    walk(api["items"], None)
    return out


def generate(api: dict, spec_name: str) -> str:
    variants = api_trace.per_thread_stream_variants(api)
    sections = _sections(api)
    out = [
        LICENSE,
        "",
        "// WARNING: This file is generated from the HIP API spec",
        f"// ({spec_name}).",
        "// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py.",
        "",
        "#pragma once",
        "",
        f"#ifndef {GUARD}",
        f"#define {GUARD}",
        "",
        f"#if {AMD_ONLY}",
        "",
        PREAMBLE,
        "",
        "#if defined(__HIP_STREAM_PER_THREAD)",
    ]
    section = None
    for v in variants:
        name = v["function"][: -len("_spt")]
        if sections.get(name) != section:
            section = sections.get(name)
            if out[-1] != "#if defined(__HIP_STREAM_PER_THREAD)":
                out.append("")
            out.append(f"// {section}")
        out.append(f"#define {name} __HIP_API_SPT({name})")
    out += ["#endif", "", '#ifdef __cplusplus\nextern "C" {\n#endif']
    for v in variants:
        out.append("")
        if v.get("deprecated"):
            out.append(f"HIP_DEPRECATED({deprecation_message(v)})")
        params = [param_text(p, cxx=False) for p in spec.params_of(v)] or ["void"]
        head = f"{v.get('return_type', 'hipError_t')} {v['function']}("
        out += wrap_call(head, params, ");")
    out += [
        "",
        '#ifdef __cplusplus\n}\n#endif  // extern "C"',
        "",
        f"#endif  // {AMD_ONLY}",
        f"#endif  // {GUARD}",
    ]
    return "\n".join(out) + "\n"
