#!/usr/bin/env python3
# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Generates HIP API artifacts from the YAML API spec.

The spec does not know which headers are generated from it: the command line
decides. hip_runtime_api.h (hand-written, in runtimes/api-headers) includes two
headers generated from the HIP runtime API spec, checked in as mirrors next to
it: the declarations shared by all platforms (spec files marked `shared: true`),
and the API that the HIP runtime implements (included for AMD only). The other
hand-written HIP headers (driver_types.h, hip_ext.h, clr's amd_hip_gl_interop.h,
...) each include a header generated from one spec file (--part); hiprtc.h
includes the one generated from the hiprtc spec. projects/hip/cmake/
HipApiHeaders.cmake has the complete command lines.

Examples (from the repository root):
    # Regenerate the mirrors (with a header of its own for DriverTypes.yaml, ...)
    python3 projects/hip/tools/hipapigen/hipapigen.py header \\
        projects/hip/api/hip_runtime_api.yaml \\
        --shared-output runtimes/api-headers/include/hip/hip_runtime_api_types.h \\
        -o runtimes/api-headers/include/hip/hip_runtime_api_decls.h \\
        --part DriverTypes=runtimes/api-headers/include/hip/driver_types_decls.h ...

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

    # Write the configuration of clr's trace probe generator (shared/rocm-trace) to <build>
    python3 projects/hip/tools/hipapigen/hipapigen.py trace-config \\
        projects/hip/api/dispatch/hip_api_trace.yaml \\
        --settings projects/clr/hipamd/src/trace/rocm_trace_hip.yaml -o <build>/rocm_trace_hip.yaml

    # Print the API list (name, signature, guarding conditions)
    python3 projects/hip/tools/hipapigen/hipapigen.py list projects/hip/api/hip_runtime_api.yaml
"""

import argparse
import difflib
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from hipapi import (  # noqa: E402
    api_trace,
    emit_header,
    exports,
    prof_str,
    pt_api,
    spec,
    trace_config,
)
from hipapi.emit_header import declarator  # noqa: E402

REPO_HIP_DIR = Path(__file__).resolve().parents[2]


def spec_display_name(spec_path: Path) -> str:
    try:
        return str(spec_path.resolve().relative_to(REPO_HIP_DIR.parent.parent))
    except ValueError:
        return spec_path.name


def cmd_header(args: argparse.Namespace) -> int:
    """Generates headers from a spec: each spec file goes to one of them.

    A file goes to the header that --part gives for it (by the file's name,
    without .yaml), else to --shared-output if it is `shared: true`, else to
    --output. Files marked `compiler_abi` go to none. The headers are
    generated in the order of their first file in the spec.
    """
    api = spec.load_spec(args.spec)
    name = spec_display_name(args.spec)
    parts: dict[str, Path] = {}
    for part in args.part or []:
        stem, sep, path = part.partition("=")
        if not sep or not stem or not path:
            sys.stderr.write(f"error: --part {part!r}: expected FILE=HEADER\n")
            return 2
        parts[stem] = Path(path)
    stems = {f["path"].stem for f in api["files"]}
    unknown = sorted(set(parts) - stems)
    if unknown:
        sys.stderr.write(f"error: --part: {args.spec} imports no {unknown}\n")
        return 2
    outputs: dict[Path, list[dict]] = {}
    for f in api["files"]:
        if f["compiler_abi"]:
            continue
        stem = f["path"].stem
        if stem in parts:
            out = parts[stem]
        elif f["shared"] and args.shared_output:
            out = args.shared_output
        else:
            out = args.output
        outputs.setdefault(out, []).append(f["item"])
    headers = []
    for out, items in outputs.items():
        if out == args.output:
            doc = emit_header.REST_DOC if args.shared_output else emit_header.API_DOC
        elif out == args.shared_output:
            doc = emit_header.SHARED_DOC
        else:
            titles = [
                it.get("title") or it.get("group") or it.get("section") for it in items
            ]
            doc = (
                "Declarations of the HIP API: "
                + ", ".join(t for t in titles if t)
                + "."
            )
        headers.append((out.name, doc, items))
    texts = emit_header.generate_headers(api, name, headers)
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


def cmd_trace_config(args: argparse.Namespace) -> int:
    """Writes the configuration of clr's trace probe generator."""
    if not args.output and not args.probes:
        sys.stderr.write("error: trace-config needs --output and/or --probes\n")
        return 2
    config = trace_config.load(args.spec, args.settings)
    ok = True
    if args.output:
        text = trace_config.generate(
            config, spec_display_name(args.settings), spec_display_name(args.spec)
        )
        ok &= write_or_check(args.output, text, args.check, args.spec)
    if args.probes:
        stale = trace_config.check_probes(config, args.probes)
        if stale:
            sys.stderr.write(
                f"{args.probes.parent}: the probes do not record the outputs and strings "
                f"of {', '.join(stale)} that the specs and {args.settings.name} give: "
                "regenerate them (see README.md there)\n"
            )
            ok = False
    return 0 if ok else 1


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
        "--part",
        action="append",
        metavar="FILE=HEADER",
        help="Output header for the spec file FILE (its name, without .yaml), included by "
        "its own hand-written header; repeat for several files",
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

    p = sub.add_parser(
        "trace-config",
        help="Write the configuration of shared/rocm-trace's probe generator for the "
        "dispatch tables",
    )
    p.add_argument("spec", type=Path, help="Dispatch table spec (api/dispatch/*.yaml)")
    p.add_argument(
        "--settings",
        type=Path,
        required=True,
        help="The trace settings the specs complete (clr's rocm_trace_hip.yaml)",
    )
    p.add_argument("-o", "--output", type=Path, help="Output configuration (YAML)")
    p.add_argument(
        "--probes",
        type=Path,
        help="Fail if these probes (their .json) do not record the configuration's "
        "outputs and strings",
    )
    p.add_argument(
        "--check",
        action="store_true",
        help="Do not write; exit 1 if the output differs from the generated one",
    )
    p.set_defaults(func=cmd_trace_config)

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
