---
author: Alexey Sachkov
created: 2026-12-23
modified: 2026-12-23
status: draft
discussion: TBD
---

# HIP API specification: generate `hip_runtime_api.h` from YAML

This RFC proposes to define the HIP runtime API in a machine- and
human-readable YAML specification and to generate `hip_runtime_api.h` from it,
as the first step towards generating every API-derived artifact (tracing,
dispatch tables, argument structs, ...) from one source.

## Motivation

`projects/hip/include/hip/hip_runtime_api.h` is a hand-written, ~11.7k line
header declaring ~550 APIs. Several tools re-derive the API from it, each in
its own way:

| Consumer | How it gets the API |
| -------- | ------------------- |
| `clr/hipamd/src/hip_prof_gen.py` (`hip_prof_str.h`, tracing) | `cxxheaderparser` on the preprocessed header |
| `hrr/tools/gen_hrr_api_args.py` (HRR capture/playback, ~4k lines) | parses the header and `hip_api_trace.hpp` |
| `clr/hipamd/src/trace/rocm_trace_hip_codegen.cmake` | preprocesses the header |
| `roctracer` (`hip_ostream_ops.h`), `rocprofiler` CTF plugin | preprocess the installed header |
| `hip-tests/catch/contract/tools/check_contract_coverage.py` | regex over the header |
| `clr/hipamd/include/hip/amd_detail/hip_api_trace.hpp` | hand-maintained dispatch table |

Hand-maintenance also lets the header drift. Building the prototype found, for
example: zero-argument functions declared `f()` (no prototype in C), member
docs attached to the wrong struct fields, `@returns` lists naming error codes
twice, functions returning `const char*` documented with error codes, and
doxygen groups that did not nest.

## Goals and non-goals

Goals:

1. A YAML spec of the HIP runtime API that contains the API and its
   documentation, and nothing that only exists to make a C header work (C/C++
   compatibility, includes, include guards, deprecation macro spelling, ...).
   The spec describes the API, not files: it does not know which headers are
   generated from it.
1. Generate the declarations of `hip_runtime_api.h` from it, equivalent to
   today's header.
1. Make the spec the source that other API-derived artifacts are generated
   from, replacing the parsers above one consumer at a time.

Non-goals (for this RFC):

1. Changing the HIP API or ABI.
1. Specifying the other HIP headers (`hip_ext.h`, `amd_detail/*`, ...). The
   approach extends to them later.

## Design

### Spec

The spec lives in `projects/hip/api/`: `hip_runtime_api.yaml` only imports,
in order, one file per doxygen group (`hip_runtime_api/GlobalDefs.yaml`,
`Memory.yaml`, `Stream.yaml`, ...), each with the group's documentation at
the top. `projects/hip/api/README.md` documents the schema. In short:

- Items in declaration order: `function`, `enum`, `struct`, `union`,
  `typedef`, `define`, `if`/`ifdef`, doxygen `group`.
- The spec describes the C API only. No includes, no header plumbing
  (pragmas, platform selection), no C++ wrappers (templates, overloads), and
  no header names. A file says whether its declarations are shared by all
  platforms (`shared: true`); the others describe the API that the HIP
  runtime implements.
- Types are named by their own name (their C++ identity); `public_name` is
  the typedef name when it differs (`struct: hipIpcMemHandle_st`,
  `public_name: hipIpcMemHandle_t`). Types are C abstract declarators
  (`char[256]`, `void (*)(void*)`).
- Names are keys: `enumerators`, function `params` and struct `fields` are
  mappings from name to properties.
- Documentation: `doc` is the doxygen brief; `doxygen` holds the other
  doxygen commands the header uses (`details`, `returns`, `note`, `see`, ...).
  `returns` can list the error codes a function returns, each with an
  optional `when`; they must be values of `hipError_t`.
- `deprecated: true` (or a message) on functions, enumerators, fields and
  groups.
- No C/C++ plumbing: `extern "C"`, `#ifdef __cplusplus`, default-argument
  macros, `[[nodiscard]]` and `HIP_DEPRECATED` machinery are generated.
- Developer notes are YAML comments; the generated header contains only code
  and doxygen documentation.

### Generator

`projects/hip/tools/hipapigen/` (Python 3.10+, PyYAML): `hipapigen.py header`
emits C/C++ headers in the HIP `.clang-format` style. Which headers are
generated is up to the generator's command line, not the spec. The spec is validated on
load (unknown keys, duplicate keys, unknown error codes, ...). `hipapi.spec`
offers a small API for other generators (`load_spec`, `iter_items` with the
`#if` conditions guarding each item, `params_of`, `fields_of`).

### `hip_runtime_api.h`

`hip_runtime_api.h` stays hand-written and small, and holds what is not API:
it includes the standard and HIP headers the API depends on, selects the
platform (NVIDIA builds include `nvidia_hip_runtime_api.h` instead of the AMD
declarations), sets the symbol visibility, and includes:

- `hip_runtime_api_types.h` (generated): the declarations shared by all
  platforms;
- `hip_runtime_api_decls.h` (generated, AMD only): the API that the HIP
  runtime implements;
- `hip_runtime_api_cxx.h` (hand-written): the C++ wrappers, which are header
  conveniences rather than API (not part of the ABI).

Two generated headers, because some of the headers `hip_runtime_api.h`
includes need types of the API (`hip_deprecated.h` uses `hipError_t`;
`driver_types.h` and the NVIDIA header use `hipMemoryType`), while the rest
of the API needs their types. The generator makes the split by the spec's
`shared` files (`--shared-output`).

### Equivalence

`hipapigen/verify_header.py` compares a generated header with a reference
header without a ROCm build: for C11, C++11, C++17 and HIP host compilation,
each with `HIP_TARGET_API_VERSION` 500–800, `HIP_ABI_IMPL`,
`__HIP_DISABLE_CPP_FUNCTIONS__` and `USE_PROF_API` (36 configurations), the
preprocessed code token streams must be identical and the same macros must be
left defined. It also compares documentation words and compiles the header.
In addition, `gen_hrr_api_args.py` and `check_contract_coverage.py` produce
byte-identical output from both headers.

### Layout and build

- `projects/hip/` owns the HIP API: the spec, the generator, and (until the
  switch) the hand-written `include/hip/hip_runtime_api.h`.
- `hip_runtime_api.h` lives in `runtimes/api-headers/include/hip/`, next to
  the other API headers (HSA, AMDF, ...), with the headers generated from the
  spec, which are checked in as mirrors. Their authoritative source is the
  spec, recorded in `runtimes/api-headers/README.md`. Because they are
  checked in, consumers that only read the headers (docs, binding generators,
  scripts) need no generator and no PyYAML.
- The hip CMake code (`projects/hip/cmake/HipApiHeaders.cmake`), which clr
  already runs through `HIP_COMMON_DIR` (`projects/hip` has no build of its
  own), regenerates the mirrors when a spec or the generator changed and
  skips them otherwise. A pre-commit hook regenerates them for changes made
  without a clr build.
- After the switch, clr assembles its HIP include tree from
  `projects/hip/include` plus `runtimes/api-headers/include/hip`, so every clr
  use of the HIP include directory (include paths, install, PCH, hiprtc,
  `hip_prof_gen.py`, trace codegen, HRR codegen check) sees the new
  `hip_runtime_api.h`. It is functionally identical to today's, so AMD and
  NVIDIA builds use it the same way.

## Plan

The change lands as a stack of PRs. `projects/hip` stays the source of truth
until step 4, which switches all consumers at once. Each step keeps the build
working.

1. **RFC** (this document).
1. **Mirror and re-layout.** Copy `hip_runtime_api.h` verbatim to
   `runtimes/api-headers/include/hip/`, then re-lay out that copy in place so
   that its code is laid out exactly like the generator's output. Comments
   and the order of declarations are untouched, so the next step's diff is
   comments and moved code only. Nothing uses the copy yet. The re-layout moves C/C++
   plumbing (`extern "C"`, `__dparm`, `HIP_DEPRECATED`, `[[nodiscard]]`
   machinery) to where the generator puts it, declares zero-argument
   functions `f(void)`, orders declaration specifiers consistently, and
   applies the generator's formatting. `verify_header.py` (step 3) shows that
   the copy is equivalent: identical preprocessed code tokens and final
   macros in all configurations, and identical comments.
1. **Spec and generator.** Add `projects/hip/api/` and
   `projects/hip/tools/hipapigen/`. The `hip_runtime_api.h` mirror keeps what
   is not API (includes, platform selection, visibility pragmas, the legacy
   `HIP_SUCCESS` constants); the declarations move to the two headers
   generated from the spec, and the C++ wrappers to the hand-written
   `hip_runtime_api_cxx.h`. Apart from these moves, the diff is in comments
   (the generator's documentation layout: `@retval` tables, uniform
   deprecation, structured groups, developer notes moved to the spec as YAML
   comments) and the banners. The code is equivalent, except for the
   position of a few declarations: `hip_deprecated.h`
   (`HIP_TARGET_API_VERSION < 600` only) is included after the shared types
   instead of in their middle, the opaque handle typedefs are grouped, and
   the leftover `hip_impl::hip_init` declaration is with the C++ wrappers.
   clr builds regenerate the generated headers when the spec changes; so
   does a pre-commit hook. Includes the one-time importer used to bootstrap
   the spec from the hand-written header, so that reviewers can reproduce it.
1. **Switch.** Delete `projects/hip/include/hip/hip_runtime_api.h`; all
   consumers use `runtimes/api-headers/include/hip`; `projects/hip` supplies the spec and the
   generator:
   - clr (HIP include tree, packaging, doxygen target), HRR codegen
     (`HrrCodegen.cmake`, `gen_hrr_api_args.py`, `hrr_dev.py`);
   - `check_contract_coverage.py` and its workflow;
   - HIP docs (doxygen input, Read the Docs checkout);
   - Fortran-bindings workflows and the contributor docs.

   Consumers of the installed header (roctracer, rocprofiler, hipfile, rccl,
   applications) are unaffected. The importer is removed.
1. **Dispatch tables.** The first consumer that generates from the spec: the
   HIP dispatch tables (`hip_api_trace.hpp` and the table-filling code in
   `hip_api_trace.cpp`). A dispatch table spec (`projects/hip/api/dispatch`)
   lists the slots of each table per step, in ABI order; slot signatures come
   from the API spec. The public header is checked in and regenerated by clr
   builds when the spec changes; the table-filling code is a build artifact,
   generated into clr's build tree.
   The `HIP_ENFORCE_ABI` checks stay hand-written, as the independent record
   of the table layout. Slot types follow the public API's parameter names,
   which HRR's generated archive structs pick up.

Each further consumer is a step of its own, in this order. A step that needs
more from the spec (new keys, new metadata) adds it to the spec and the
generator in that same step: the spec grows with its consumers, and step 3
only holds what the header itself needs.

1. **Exported entry points.** clr's `hip_table_interface.cpp`: ~570
   hand-written exported functions, each calling its dispatch table slot
   (`hipMalloc(...) { TRY; return GetHipDispatchTable()->hipMalloc_fn(...);
   CATCH; }`). Generated into clr's build tree, like the table-filling code.
   The dispatch table spec says which tables have entry points and, where
   it differs from the slot name, which exported function calls a slot.
1. **Profiling strings and API IDs.** `hip_prof_str.h` (API IDs, argument
   structs, callbacks) from the spec instead of `hip_prof_gen.py` parsing
   the preprocessed header. API IDs are ABI for tracing tools: the spec
   needs a stable ID order (e.g. the dispatch tables' append-only order).
1. **Per-thread default stream variants.** `amd_hip_runtime_pt_api.h` (the
   `*_spt` declarations and the `HIP_API_PER_THREAD_DEFAULT_STREAM`
   remapping). The spec marks the APIs that have a per-thread variant; the
   dispatch table spec then no longer special-cases `_spt` names.
1. **Export map.** `hip_hcc.map.in` (the versioned symbol nodes of
   libamdhip64). Symbol versions are ABI of the AMD runtime, not of the
   platform-neutral API, so they go to an export spec of their own
   (`api/exports`), which lists the symbols of each version; the generator
   checks that every entry point of the dispatch tables is exported. The
   Windows `.def` (the same symbols, with platform differences) can follow.
1. **Trace probes.** clr's trace codegen (`hip_trace_probes.{h,cpp,json}`),
   which reads the headers plus `rocm_trace_hip.yaml`. The spec gains the
   parameter annotations that file carries (null-terminated strings, array
   lengths given by another parameter), and the side file shrinks to
   tracing-only settings.
1. **rocprofiler-sdk.** `runtime_api_id.h`, `api_args.h` and the argument
   printers (`details/ostream.hpp`, `format.hpp`), hand-maintained today
   (same stable-ID requirement as the profiling strings).
1. **roctracer.** The argument printers that `gen_ostream_ops.py` generates
   by parsing the header.
1. **HRR.** The archive argument structs and capture/playback shims directly
   from the specs instead of `gen_hrr_api_args.py` parsing
   `hip_api_trace.hpp` and the headers.
1. **NVIDIA implementation.** `hipother`'s `nvidia_hip_runtime_api.h`: the
   1:1 forwarders (`hipMalloc` -> `cudaMalloc`) from a CUDA mapping in the
   spec, and a check that every API the HIP runtime implements has an
   NVIDIA definition with the same signature.
1. **Language bindings.** The Fortran bindings (rocm-fortran-generator) and
   the Rust bindings read the spec instead of the headers.
1. **Documentation.** `deprecated_api_list.rst` from the spec's deprecation
   data (plus the version that deprecated each API) and the reference pages
   of the doxygen groups (`reference/hip_runtime_api/modules/*.rst`).
1. **Contract coverage.** `check_contract_coverage.py` counts the APIs from
   the spec instead of matching the headers with regular expressions.
1. **Other HIP headers.** Specs for `hip_ext.h`, the GL interop header and
   the other headers that declare API functions, replacing the `functions`
   section of the dispatch table spec.

## Open questions

1. **Transition window.** Between steps 2 and 4, a change to
   `projects/hip/include/hip/hip_runtime_api.h` must also be made in the spec
   (step 3 on). Should CI compare the two headers with `verify_header.py`
   during that window?
1. **Deprecation warnings for enumerators and fields.** The spec marks them
   deprecated, but the header emits no compiler attribute for them, as today.
   Should it?
