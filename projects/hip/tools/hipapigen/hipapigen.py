#!/usr/bin/env python3
# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Generates HIP API artifacts from the YAML API spec.

The spec does not know which headers are generated from it: the command line
decides. hip_runtime_api.h (hand-written, in runtimes/api-headers) includes two
headers generated from the HIP runtime API spec, checked in as mirrors next to
it: the declarations shared by all platforms (spec files marked `shared: true`),
and the API that the HIP runtime implements (included for AMD only).

Examples (from the repository root):
    # Regenerate the mirrors
    python3 projects/hip/tools/hipapigen/hipapigen.py header \\
        projects/hip/api/hip_runtime_api.yaml \\
        --shared-output runtimes/api-headers/include/hip/hip_runtime_api_types.h \\
        -o runtimes/api-headers/include/hip/hip_runtime_api_decls.h

    # Fail if a mirror is out of date (add --check)
    python3 projects/hip/tools/hipapigen/hipapigen.py header \\
        projects/hip/api/hip_runtime_api.yaml \\
        --shared-output runtimes/api-headers/include/hip/hip_runtime_api_types.h \\
        -o runtimes/api-headers/include/hip/hip_runtime_api_decls.h --check

    # Regenerate clr's dispatch table header (clr builds generate the .inc)
    python3 projects/hip/tools/hipapigen/hipapigen.py api-trace \\
        projects/hip/api/dispatch/hip_api_trace.yaml \\
        --header projects/clr/hipamd/include/hip/amd_detail/hip_api_trace.hpp

    # Regenerate clr's hip_prof_str.h (API callback IDs, argument structs)
    python3 projects/hip/tools/hipapigen/hipapigen.py prof-str \\
        projects/hip/api/profiling/hip_api_ids.yaml \\
        --header projects/clr/hipamd/include/hip/amd_detail/hip_prof_str.h

    # Regenerate clr's amd_hip_runtime_pt_api.h (per-thread default stream variants)
    python3 projects/hip/tools/hipapigen/hipapigen.py pt-api \\
        projects/hip/api/hip_runtime_api.yaml \\
        --header projects/clr/hipamd/include/hip/amd_detail/amd_hip_runtime_pt_api.h

    # Regenerate clr's hip_hcc.map.in (version script of the exported symbols)
    python3 projects/hip/tools/hipapigen/hipapigen.py exports \\
        projects/hip/api/dispatch/hip_api_trace.yaml \\
        --extra projects/clr/hipamd/src/amdhip64_exports.yaml \\
        --map projects/clr/hipamd/src/hip_hcc.map.in

    # Print the API list (name, signature, guarding conditions)
    python3 projects/hip/tools/hipapigen/hipapigen.py list projects/hip/api/hip_runtime_api.yaml
"""

import argparse
import difflib
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from hipapi import api_trace, emit_header, exports, prof_str, pt_api, spec  # noqa: E402
from hipapi.emit_header import declarator  # noqa: E402

REPO_HIP_DIR = Path(__file__).resolve().parents[2]


def spec_display_name(spec_path: Path) -> str:
    try:
        return str(spec_path.resolve().relative_to(REPO_HIP_DIR.parent.parent))
    except ValueError:
        return spec_path.name


def cmd_header(args: argparse.Namespace) -> int:
    api = spec.load_spec(args.spec)
    name = spec_display_name(args.spec)
    if args.shared_output:
        texts = emit_header.generate_split_headers(
            api, name, args.shared_output.name, args.output.name
        )
        outputs = [args.shared_output, args.output]
    else:
        texts = [emit_header.generate_header(api, name, args.output.name)]
        outputs = [args.output]
    ok = True
    for path, text in zip(outputs, texts):
        ok &= write_or_check(path, text, args.check, args.spec)
    return 0 if ok else 1


def write_or_check(path: Path, text: str, check: bool, source: Path) -> bool:
    """Writes `text` to `path` if it changed; with `check`, reports instead. True if up to date."""
    current = path.read_text() if path.exists() else ""
    if current == text:
        return True
    if check:
        sys.stderr.write(f"{path} is out of date with {source}. Regenerate it.\n")
        sys.stderr.writelines(
            difflib.unified_diff(
                current.splitlines(True),
                text.splitlines(True),
                str(path),
                "generated",
                n=2,
            )
        )
        return False
    # Written only on change, so that builds depending on the header do not
    # rerun needlessly.
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(text)
    return True


def cmd_api_trace(args: argparse.Namespace) -> int:
    """Generates clr's dispatch table files from the dispatch table spec."""
    if not args.header and not args.source and not args.entry_points:
        sys.stderr.write(
            "error: api-trace needs --header, --source and/or --entry-points\n"
        )
        return 2
    data, tables = api_trace.load(args.spec)
    name = spec_display_name(args.spec)
    ok = True
    if args.header:
        text = api_trace.generate_header(data, tables, name)
        ok &= write_or_check(args.header, text, args.check, args.spec)
    if args.source:
        text = api_trace.generate_source(data, tables, name)
        ok &= write_or_check(args.source, text, args.check, args.spec)
    if args.entry_points:
        text = api_trace.generate_entry_points(data, tables, name)
        ok &= write_or_check(args.entry_points, text, args.check, args.spec)
    return 0 if ok else 1


def cmd_prof_str(args: argparse.Namespace) -> int:
    """Generates clr's hip_prof_str.h from the HIP API callback ID spec."""
    apis, reserved, no_id = prof_str.load(args.spec)
    text = prof_str.generate(apis, reserved, no_id, spec_display_name(args.spec))
    return 0 if write_or_check(args.header, text, args.check, args.spec) else 1


def cmd_pt_api(args: argparse.Namespace) -> int:
    """Generates clr's amd_hip_runtime_pt_api.h (per-thread default stream variants)."""
    api = spec.load_spec(args.spec)
    text = pt_api.generate(api, spec_display_name(args.spec))
    return 0 if write_or_check(args.header, text, args.check, args.spec) else 1


def cmd_exports(args: argparse.Namespace) -> int:
    """Generates clr's hip_hcc.map.in: the HIP API and the runtime's other exports."""
    versions = exports.load(args.spec, args.extra)
    text = exports.generate_map(versions, spec_display_name(args.extra))
    return 0 if write_or_check(args.map, text, args.check, args.spec) else 1


def cmd_list(args: argparse.Namespace) -> int:
    """Lists the functions of the API: a minimal example of a non-header generator."""
    api = spec.load_spec(args.spec)
    for item, conds in spec.iter_items(api["items"]):
        if "function" not in item:
            continue
        params = ", ".join(
            declarator(p["type"], p["name"]) for p in spec.params_of(item)
        )
        sig = f"{item.get('return_type', 'hipError_t')} {item['function']}({params})"
        guard = " && ".join(conds)
        print(f"{sig}" + (f"    [if {guard}]" if guard else ""))
    return 0


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__.splitlines()[0],
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="\n".join(__doc__.splitlines()[2:]),
    )
    sub = parser.add_subparsers(dest="command", required=True)

    p = sub.add_parser("header", help="Generate C/C++ headers from a spec")
    p.add_argument("spec", type=Path, help="Top-level YAML spec file")
    p.add_argument(
        "-o",
        "--output",
        type=Path,
        required=True,
        help="Output header: the API (without the shared declarations if --shared-output "
        "is given)",
    )
    p.add_argument(
        "--shared-output",
        type=Path,
        help="Output header for the declarations shared by all platforms (spec files "
        "marked `shared: true`), which hand-written headers included before --output "
        "may need",
    )
    p.add_argument(
        "--check",
        action="store_true",
        help="Do not write; exit 1 if an output differs from the generated header",
    )
    p.set_defaults(func=cmd_header)

    p = sub.add_parser(
        "api-trace",
        help="Generate the dispatch table files from the dispatch table spec",
    )
    p.add_argument("spec", type=Path, help="Dispatch table spec (api/dispatch/*.yaml)")
    p.add_argument(
        "--header", type=Path, help="Output hip_api_trace.hpp (public, checked in)"
    )
    p.add_argument(
        "--source",
        type=Path,
        help="Output hip_api_trace_tables.inc (included by hip_api_trace.cpp; a build artifact)",
    )
    p.add_argument(
        "--entry-points",
        type=Path,
        help="Output hip_api_entry_points.inc (included by hip_table_interface.cpp; a build "
        "artifact)",
    )
    p.add_argument(
        "--check",
        action="store_true",
        help="Do not write; exit 1 if an output differs from the generated one",
    )
    p.set_defaults(func=cmd_api_trace)

    p = sub.add_parser(
        "prof-str", help="Generate hip_prof_str.h from the HIP API callback ID spec"
    )
    p.add_argument("spec", type=Path, help="Callback ID spec (api/profiling/*.yaml)")
    p.add_argument(
        "--header",
        type=Path,
        required=True,
        help="Output hip_prof_str.h (public, checked in)",
    )
    p.add_argument(
        "--check",
        action="store_true",
        help="Do not write; exit 1 if the output differs from the generated one",
    )
    p.set_defaults(func=cmd_prof_str)

    p = sub.add_parser(
        "pt-api",
        help="Generate amd_hip_runtime_pt_api.h (per-thread default stream variants)",
    )
    p.add_argument("spec", type=Path, help="Top-level YAML spec file")
    p.add_argument(
        "--header",
        type=Path,
        required=True,
        help="Output amd_hip_runtime_pt_api.h (public, checked in)",
    )
    p.add_argument(
        "--check",
        action="store_true",
        help="Do not write; exit 1 if the output differs from the generated one",
    )
    p.set_defaults(func=cmd_pt_api)

    p = sub.add_parser(
        "exports",
        help="Generate hip_hcc.map.in, the version script of the HIP runtime, from the "
        "HIP API specs",
    )
    p.add_argument(
        "spec",
        type=Path,
        help="Dispatch table spec (api/dispatch/*.yaml), with the API spec it uses",
    )
    p.add_argument(
        "--extra",
        type=Path,
        required=True,
        help="The runtime's exports besides the API (clr's amdhip64_exports.yaml)",
    )
    p.add_argument(
        "--map", type=Path, required=True, help="Output version script (hip_hcc.map.in)"
    )
    p.add_argument(
        "--check",
        action="store_true",
        help="Do not write; exit 1 if the output differs from the generated one",
    )
    p.set_defaults(func=cmd_exports)

    p = sub.add_parser("list", help="List the functions defined by a spec")
    p.add_argument("spec", type=Path, help="Top-level YAML spec file")
    p.set_defaults(func=cmd_list)

    args = parser.parse_args(argv)
    try:
        return args.func(args)
    except spec.SpecError as e:
        sys.stderr.write(f"error: {e}\n")
        return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
