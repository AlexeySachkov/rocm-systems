# HIP API specification

The HIP runtime API is defined in YAML. The YAML spec is the source of truth
for the declarations of `hip_runtime_api.h`, which are generated from it into
headers that `hip_runtime_api.h` includes (see
[Headers](#headers)). They are checked in as mirrors in
`runtimes/api-headers/include/hip/`. Other API-derived artifacts can be
generated from the same spec. Examples are tracing callbacks, dispatch
tables, API ID enums, argument structs and argument printers, which are
hand-written or parsed from the header today. See `docs/rfcs/hip-api-spec.md`.

## Layout

```
projects/hip/
├── api/
│   ├── hip_runtime_api.yaml        # the HIP runtime's API (libamdhip64): imports the files below
│   ├── hip_runtime_api/            # one file per doxygen group or section: GlobalDefs.yaml,
│   │                               # Memory.yaml, DriverTypes.yaml, GLInterop.yaml, Compiler.yaml, ...
│   ├── hiprtc.yaml                 # the runtime compilation API (libhiprtc)
│   ├── hiprtc/
│   ├── dispatch/hip_api_trace.yaml # the dispatch tables (see "Dispatch tables")
│   └── profiling/hip_api_ids.yaml  # the API callback IDs (see "Callback IDs")
├── cmake/HipApiHeaders.cmake       # build: regenerates the mirrors; HIP include tree
└── tools/hipapigen/
    ├── hipapigen.py                # generator CLI
    ├── hipapi/                     # spec loading/validation, header emitter, doc helpers
    ├── verify_header.py            # equivalence checker (generated vs. reference header)
    └── test_hipapigen.py           # unit tests

runtimes/api-headers/include/hip/
├── hip_runtime_api.h               # hand-written: includes, platform selection
├── hip_runtime_api_cxx.h           # hand-written: C++ wrappers (templates, overloads)
├── hip_runtime_api_types.h         # GENERATED mirror, do not edit
├── hip_runtime_api_decls.h         # GENERATED mirror, do not edit
├── driver_types.h, hip_ext.h, ...  # hand-written: include the generated *_decls.h below
└── driver_types_decls.h, ...       # GENERATED mirrors, do not edit

projects/clr/hipamd/include/hip/amd_detail/
├── amd_hip_gl_interop.h, ...       # hand-written: include the generated *_decls.h below
└── amd_hip_gl_interop_decls.h, ... # GENERATED, do not edit
```

## Workflow

Edit the YAML and build clr: the build regenerates the mirrors when a spec or
the generator changed (`hip_api_headers_generate()` in
`cmake/HipApiHeaders.cmake`, which clr runs), and skips it otherwise. Commit
the regenerated mirrors with the spec. Without a clr build, regenerate them by
hand (from the repository root):

```bash
python3 projects/hip/tools/hipapigen/hipapigen.py header projects/hip/api/hip_runtime_api.yaml \
    --shared-output runtimes/api-headers/include/hip/hip_runtime_api_types.h \
    -o runtimes/api-headers/include/hip/hip_runtime_api_decls.h
```

The `hipapigen` pre-commit hook does the same whenever the spec, the generator
or a mirror changes, and fails the commit if a mirror was stale.

clr builds with the HIP include tree assembled from `projects/hip/include` and
`runtimes/api-headers/include/hip` (`hip_api_include_dir()`), and installs it.

Other commands:

```bash
# CI-style check: exit 1 and print a diff if a mirror is stale
python3 projects/hip/tools/hipapigen/hipapigen.py header projects/hip/api/hip_runtime_api.yaml \
    --shared-output runtimes/api-headers/include/hip/hip_runtime_api_types.h \
    -o runtimes/api-headers/include/hip/hip_runtime_api_decls.h --check

# List all functions with their signatures and guarding #if conditions
python3 projects/hip/tools/hipapigen/hipapigen.py list projects/hip/api/hip_runtime_api.yaml

# Unit tests (include "mirror is up to date")
python3 -m unittest projects/hip/tools/hipapigen/test_hipapigen.py

# Check that hip_runtime_api.h is equivalent to a reference one (no ROCm build
# needed), e.g. after changing the generator
python3 projects/hip/tools/hipapigen/verify_header.py \
    --reference old/hip_runtime_api.h \
    --generated runtimes/api-headers/include/hip/hip_runtime_api*.h
```

The tools only need Python 3.10+ and PyYAML. `verify_header.py` also needs
`gcc`/`g++`, plus a ROCm `clang` for the HIP-mode checks.

## Schema

A spec is a tree of *items*. Every item is a YAML mapping. Its kind is the
first key that names a kind, e.g. `function: hipMalloc` or `enum: hipMemoryType`.
Items keep their order, which is the declaration order in the headers.

The spec describes the API, not files: it has no includes, and it does not
know which headers are generated from it (see [Headers](#headers)). It holds
what we want in the headers, not incidental header text:

- The generated headers contain only code and doxygen documentation.
  Developer notes, TODOs and section labels are YAML `#` comments in the spec.
- Docs that only repeat a declaration's name are omitted; doxygen documents
  every declaration anyway.
- Structure is added only for doxygen constructs the header uses (see
  [Documentation](#documentation)).
- The license header and the "generated file" banner are emitted by the
  generator.

Top level (`hip_runtime_api.yaml`, `hiprtc.yaml`): `items`, a list of `import`
items and nothing else. Each top-level file describes the API of one library:
`hip_runtime_api.yaml` the HIP runtime's (libamdhip64: the runtime API, the
types it uses, its extensions, the functions the compiler calls),
`hiprtc.yaml` the runtime compilation library's (libhiprtc). Each imported
file holds one item and imports nothing: a doxygen group with its title and
documentation, or a `section`, a titled and documented list of items that is
not a doxygen group (its items are emitted, nothing else). So every file's
documentation is at its top.

A file says whether its declarations are shared by all platforms with
`shared: true` next to its top-level keys (`GlobalDefs.yaml`: `hipError_t`,
`hipDeviceProp_t`, ...). The other files describe the API that the HIP runtime
implements: on NVIDIA, `nvidia_hip_runtime_api.h` provides the API on top of
CUDA instead. Platform selection is not part of the spec (see
[Headers](#headers)).

A file marked `compiler_abi: true` (`Compiler.yaml`) holds the functions that
the code the compiler generates calls (`__hipRegisterFunction`, ...), not
programs: no header declares them, but they are part of the runtime's API
(exported, traced).
A file marked `phased_out: true` (`PhasedOut.yaml`) holds APIs that the runtime
no longer implements nor exports, which only keep their (empty) dispatch table
slots: no header declares them.

### Functions

```yaml
- function: hipMallocAsync
  export: hip_5.1                  # the symbol version (see "Exported symbols")
  params:                          # name -> parameter, in declaration order
    dev_ptr:
      type: void**
      dir: out                     # in | out | inout -> "@param [out]"
      doc: Returned device pointer of memory allocation
    stream:
      type: hipStream_t
      dir: in
      default: 0                   # default argument (C++ only)
      doc: The stream establishing the stream ordering contract
  doc: Allocates memory with stream ordered semantics
  doxygen:
    returns: '#hipSuccess, #hipErrorInvalidValue'
    details: Inserts a memory allocation operation into @p stream.
    see: hipFreeAsync
```

Every function has `export` (but the phased-out ones): the HIP API consists of
the functions the HIP runtime exports, and `export` names the symbol version that exports it (see
[Exported symbols](#exported-symbols)). An inline versioned alias
(`hipChooseDevice`, ...) gives the version of the function of its name that
the runtime exports (the previous ABI). Optional function keys:

- `return_type`: defaults to `hipError_t`.
- `deprecated`: see [Deprecation](#deprecation).
- `specifiers`: e.g. `[static, inline]`, `[static, __host__, inline]`.
- `body`: function body, for the versioned aliases of the API, inline
  (`hipGetDeviceProperties` -> `hipGetDevicePropertiesR0600`). Other inline
  helpers (`make_hipPos`, ...) are not API and are written by hand.
- `attributes`: leading `__attribute__((...))` attributes.
- `per_thread_stream: {export: <version>}`: the HIP runtime also implements
  and exports, in that symbol version, `<api>_spt`, the
  API on the per-thread default stream (hipStreamPerThread). Its parameters
  and defaults are the API's, except that a stream that defaults to the
  legacy default stream defaults to hipStreamPerThread. They are declared in
  clr's generated `hip/amd_detail/amd_hip_runtime_pt_api.h`, which also maps
  the API to its variant when the application defines
  `HIP_API_PER_THREAD_DEFAULT_STREAM`; clr builds regenerate it when the spec
  changes, and so does the `hipapigen-pt-api` pre-commit hook. The dispatch
  table spec can only have `<api>_spt` slots for these APIs.

`params` maps each parameter name to its `type` and optional `dir`,
`default` and `doc`, in declaration order. Omit it for functions
without parameters (emitted as `f(void)`). Types are C abstract declarators:
function pointers are `type: void (*)(void* data)`, arrays `type: char[256]`
(the generator puts the name where C wants it: `char name[256]`). Generators get the ordered
list with names from `hipapi.spec.params_of(item)`.

### Documentation

Every item can have `doc`, a plain string that is the doxygen brief. Anything
more goes under `doxygen`, whose keys are the doxygen commands the header
uses:

| Key       | Doxygen      | Value                                        |
| --------- | ------------ | -------------------------------------------- |
| `brief`   | `@brief`     | string; `doc` is the usual spelling, not both |
| `tparam`  | `@tparam`    | string or list of strings                    |
| `returns` | `@returns` / `@retval` | string, or a list of error codes (below) |
| `details` | detailed description (untagged paragraphs) | string, may span paragraphs and contain `@code` blocks |
| `note`    | `@note`      | string or list of strings                    |
| `warning` | `@warning`   | string or list of strings                    |
| `bug`     | `@bug`       | string or list of strings                    |
| `see`     | `@see`       | string or list of strings                    |
| `ingroup` | `@ingroup`   | string or list of strings                    |

`returns` takes free text (`@returns ...`), or for functions returning an
error enum such as `hipError_t`, the list of codes the function can return.
Each entry is a code name or a `code` with a `when` condition. A list of code
names alone is written on one line (wrapped at 100 columns):

```yaml
  doxygen:
    returns: [hipSuccess, hipErrorInvalidValue]
```

```yaml
  doxygen:
    returns:
    - hipSuccess
    - hipErrorOutOfMemory
    - code: hipErrorInvalidValue
      when: bad context, null *ptr
```

The generator emits one `@retval #<code> <when>` per entry, which doxygen
renders as a "Return values" table that links every code to its enumerator.
Loading a spec checks that listed codes are values of the function's return
type and are listed once. It also checks that `#hipError...` references in
free-text `returns` exist.

Parameters, enumerators and struct fields have a `doc` string only. Inline
commands (`@p`, `@ref`, `@c`) are written in the text as usual. The generator
emits the sections in this order: brief, tparam, params, returns, details,
note, warning, bug, see, ingroup. It wraps single-paragraph values at 100
columns, so don't wrap them by hand.

### C and C++

The spec does not deal with C/C++ compatibility; the generator does. It
never contains `__cplusplus`, `extern "C"` or `__dparm`, and a unit test
enforces this. The generator:

- gives C linkage to the functions: a generated header that declares
  functions is wrapped in `extern "C"` under `#ifdef __cplusplus`.
- emits default arguments of functions as `__dparm(x)` (`= x` in C++,
  nothing in C).
- emits `nodiscard: true` enums with `[[nodiscard]]` when compiling as C++17.
- emits a struct's `constructor` (`specifiers`, `params`, `initializers`) for
  C++ only.


### Deprecation

Functions, enumerators, struct fields, macros and doxygen groups can be marked
`deprecated: true`. Instead of `true`, a message can say what to use
instead, e.g. `deprecated: use hipHostMalloc instead`. The generator emits:

| Entity      | Generated                                                                        |
| ----------- | -------------------------------------------------------------------------------- |
| function    | `HIP_DEPRECATED(HIP_DEPRECATED_MSG)` (or `HIP_DEPRECATED("<message>")`), ` [Deprecated]` appended to the brief, and `@warning This API is deprecated.` (or `deprecated: <message>.`) |
| enumerator, field, macro | "Deprecated." (or "Deprecated: <message>.") appended to the doc          |
| group       | ` [Deprecated]` appended to the title                                            |

So the docs do not say it again: the spec rejects `@deprecated` in a doc, and
a deprecated item's warning that it is deprecated.

Deprecating an item does not move it: it stays in its file, marked
`deprecated`. `Legacy.yaml` holds the API that is kept only for backwards
compatibility (the pre-6.0 `hipDeviceProp_t` and the functions that use it).

The `HIP_DEPRECATED` and `HIP_DEPRECATED_MSG` macros are generated too. Other
HIP headers use them, and `HIP_ABI_IMPL` disables them. Enumerators and fields
get no compiler attribute, as before: adding one would start emitting warnings
in user code that uses them.

### Types, macros, preprocessor

| Kind                   | Keys                                                                    |
| ---------------------- | ----------------------------------------------------------------------- |
| `enum`                 | type name, `public_name`, `c_typedef`, `nodiscard`, `attributes`, `base`, `doc`, `doxygen`, `enumerators` |
| `struct` / `union`     | type name, `public_name`, `c_typedef`, `size` (struct), `doc`, `doxygen`, `fields`, `constructor` (struct) |
| `typedef`              | alias name, `type`, `doc`, `doxygen`                       |
| `define`               | macro name, `params`, `value`, `deprecated`, `doc`, `doxygen` |
| `undef`                | macro name                                                              |
| `if`/`ifdef`/`ifndef`  | condition, `then`, `elifs: [{elif: cond, then: [...]}]`, `else`         |
| `group`                | doxygen group name, `title`, `deprecated`, `doc`, `doxygen`, `items`    |
| `section`              | title, `doc`, `items`; not a doxygen group: only its items are emitted  |
| `import`               | path of a YAML file holding one item; only in the top-level file        |

The value of `struct`/`union`/`enum` is the name of the type, e.g.
`struct: hipDeviceProp_t`. It is the type's identity in C++ (mangled names,
RTTI, debug info, tools that print types), so it must not change. The
generator emits `typedef struct hipDeviceProp_t {...} hipDeviceProp_t;`
because C needs the typedef to use the bare name. Two optional keys cover the
exceptions:

- `public_name`: the typedef name, when it differs from the type name. These
  are CUDA-style names such as `struct: hipIpcMemHandle_st` with
  `public_name: hipIpcMemHandle_t`: code uses `hipIpcMemHandle_t`, and can
  forward-declare `struct hipIpcMemHandle_st`.
- `c_typedef: false`: no typedef is emitted (`enum hipLimit_t {...};`), so C
  code must write `enum hipLimit_t`. This is kept for the few enums that were
  declared this way, to avoid adding new type names to the C API.

Enumerators are a mapping from name to an optional `value` and `doc`, in
declaration order (enumerators without a `value` continue from the previous
one, as in C). An enumerator with neither is written with an empty value:

```yaml
- enum: hipError_t
  enumerators:
    hipSuccess:
      value: 0
      doc: Successful completion.
    hipErrorInvalidValue:
      value: 1
    hipErrorTbd:
```

Struct and union `fields` work the same way: a mapping from field name to
`type` (e.g. `char[256]`) and optional `bits`, `doc` and `deprecated`, in declaration
order. A nested aggregate has `struct` or `union`: like a top-level one, the
name of its type with its `fields` next to it, or, if its type has no name,
directly its fields. An anonymous member is keyed by its keyword and maps
directly to its fields:

```yaml
- struct: hipDevResource_st
  public_name: hipDevResource
  fields:
    type:
      type: hipDevResourceType
    union:                       # anonymous union
      sm:
        type: hipDevSmResource
    tileExtent:                  # member of an unnamed struct type
      struct:
        width:
          type: unsigned int
          doc: Width of sparse tile in elements
```

A struct with several anonymous members, or with unnamed bit-fields, keys each
with a name of its own, which C does not see, and marks it `anonymous: true`:

```yaml
- struct: hipGpuActivityExt
  size: 128                      # the size is ABI: a C++ static_assert checks it
  fields:
    flags:                       # union { uint64_t raw; struct { ... }; };
      anonymous: true
      union:
        raw:
          type: uint64_t
        bits:
          anonymous: true
          struct:
            op:
              type: uint64_t
              bits: 3
            reserved:            # uint64_t : 61;
              anonymous: true
              type: uint64_t
              bits: 61
```

Generators get the ordered list with names from `hipapi.spec.fields_of(item)`.
Duplicate keys anywhere in a spec are an error (YAML would silently keep the
last one).

Groups become `@defgroup Name Title` + `@{` ... `@}`; their `doc`/`doxygen`
(including `ingroup` for a parent group) follow `@{`. A group cannot span a preprocessor conditional. To continue
a group in another place, add another `group` item with the same name and no
title; the generator emits `@addtogroup Name` for every occurrence after the
first. `GlobalDefs`, `API` and `StreamO` are continued this way.

Integer literals are written unquoted (`value: 0x80000000`, `bits: 1`,
`default: 0`). The loader keeps their spelling, so hex values stay hex in the
header. Quote values that YAML would read as something else, e.g.
`default: 'NULL'` (YAML reads `NULL` as null).

The spec is validated on load. Unknown keys, unknown kinds and bad parameter
directions are errors.

The spec describes a C API: C++ wrappers (templates such as
`hipMalloc<T>(T**, size_t)` and overloads) are header conveniences, not part
of the ABI, and are not in the spec. They are written by hand in
`hip_runtime_api_cxx.h` (see [Headers](#headers)). So are inline C helpers
that the runtime does not export (`make_hipPitchedPtr` in `driver_types.h`,
...). A function that overloads
another, i.e. re-declares its name with different parameter types under
compatible conditions, is an error; versioned alternatives in exclusive `#if`
branches are not overloads.

## Headers

The generator's command line decides which headers are generated, the spec
does not. `hip_runtime_api.h` is hand-written: it includes the headers that the
API depends on, selects the platform, and includes two headers generated from
the spec (`hipapigen.py header --shared-output ... -o ...`):

- `hip_runtime_api_types.h`: the declarations shared by all platforms (spec
  files marked `shared: true`);
- `hip_runtime_api_decls.h`: the API that the HIP runtime implements, which
  `hip_runtime_api.h` includes for AMD only.

The split exists because some hand-written headers need types of the API,
while the rest of the API needs their types:

| `hip_runtime_api.h` includes | Why |
| ---------------------------- | --- |
| standard headers | `size_t`, `uint64_t`, `UINT_MAX`, ...; `std::forward` (C++ wrappers) |
| `hip/hip_version.h`, `hip/hip_common.h` | platform macros, `HIP_API_VERSION`, `HIP_TARGET_API_VERSION` |
| `hip/linker_types.h` | `hipJitOption`, ... (`hipLink*` APIs) |
| **`hip_runtime_api_types.h`** | generated |
| `hip/hip_deprecated.h` (`HIP_TARGET_API_VERSION < 600`) | `hipDeviceProp_tR0000`; uses `hipError_t`, `hipDeviceArch_t` |
| AMD: `amd_detail/host_defines.h`, `driver_types.h`, `texture_types.h`, `surface_types.h` | `hipArray_t`, `hipTextureObject_t`, ...; `driver_types.h` uses `hipMemoryType` |
| NVIDIA: `nvidia_detail/nvidia_hip_runtime_api.h` | the API on top of CUDA, instead of the AMD declarations; uses `hipMemoryType`, `hipError_t`, ... |
| **`hip_runtime_api_decls.h`** (AMD) | generated |
| `hip_runtime_api_cxx.h` (hand-written) | C++ wrappers: templates and overloads of the API (both platforms) |
| `amd_detail/amd_hip_runtime_pt_api.h` (after the include guard) | `*_spt` per-thread default stream variants of the API |
| `amd_detail/hip_prof_str.h` (`USE_PROF_API`) | runtime profiling and tracing support |

The second header continues the first: doxygen groups opened in the first are
continued, and macros defined there are not defined again.

The other hand-written HIP headers include headers generated from one spec file
each (`--part FILE=HEADER`, by the file's name):

| Hand-written header | Includes (generated) | Spec file | Keeps by hand |
| ------------------- | -------------------- | --------- | ------------- |
| `driver_types.h` | `driver_types_decls.h` | `DriverTypes.yaml` | the NVIDIA branch |
| `texture_types.h` | `texture_types_decls.h` | `TextureTypes.yaml` | the C++ `texture<>` template, `hipTexRef` |
| `surface_types.h` | `surface_types_decls.h` | `SurfaceTypes.yaml` | |
| `library_types.h` | `library_types_decls.h` | `LibraryTypes.yaml` | the NVIDIA branch |
| `linker_types.h` | `linker_types_decls.h` | `LinkerTypes.yaml` | |
| `hip_deprecated.h` | `hip_deprecated_decls.h` | `Legacy.yaml` | |
| `amd_detail/amd_channel_descriptor.h` | `amd_channel_descriptor_decls.h` | `ChannelDescriptor.yaml` | the C++ `hipCreateChannelDesc<T>()` overloads |
| `amd_detail/amd_hip_gl_interop.h` | `amd_hip_gl_interop_decls.h` | `GLInterop.yaml` | |
| `amd_detail/hip_profiler_ext.h` | `hip_profiler_ext_decls.h` | `ProfilerExt.yaml` | the `hipCopyKindIsSDMAExt` inline helper |
| `amd_detail/hip_runtime_prof.h` | `hip_runtime_prof_decls.h` | `RuntimeProf.yaml` | |
| `amd_detail/amd_hip_runtime.h` | `amd_hip_runtime_decls.h` | `Debugger.yaml` | the device-side runtime |
| `hiprtc.h` | `hiprtc_decls.h` (from `hiprtc.yaml`) | `hiprtc/*.yaml` | the NVIDIA branch, visibility pragmas |

The headers of `projects/hip/include` are mirrored in
`runtimes/api-headers/include/hip`, like `hip_runtime_api.h`; clr's AMD headers
include theirs from `amd_detail`. Headers are generated in the order of their
first spec file, which is the order the HIP headers include them.

Header implementation details stay in `hip_runtime_api.h` too, e.g. the
`#pragma GCC visibility push(default)` around the API declarations, so that
code built with `-fvisibility=hidden` still sees them with default visibility.

## Dispatch tables

The dispatch tables (`HipDispatchTable`, `HipCompilerDispatchTable`) hold a
pointer to every HIP API function; tools such as rocprofiler intercept the API
through them. `dispatch/hip_api_trace.yaml` lists the slots of each table, in
ABI order, and nothing else; the signatures come from the API spec
(`hip_runtime_api.yaml`, next to the `dispatch` directory). It generates:

- clr's `hip/amd_detail/hip_api_trace.hpp` (version macros, `t_<api>` slot
  types, the table structs). It is public, so it is checked in; clr builds
  regenerate it when the spec changes, as for the generated API headers, and so does
  the `hipapigen-api-trace` pre-commit hook.
- `hip_api_trace_tables.inc` (declarations of the `hip::` implementations and
  the `UpdateDispatchTable()` functions that fill the tables), which clr's
  `hip_api_trace.cpp` includes.
- `hip_api_entry_points.inc`, the exported HIP API functions, which clr's
  `hip_table_interface.cpp` includes. Each calls its slot and turns C++
  exceptions into the return value (`TRY`/`CATCH`, defined by
  `hip_table_interface.cpp`):

  ```cpp
  HIP_PUBLIC_API hipError_t hipMalloc(void** ptr, size_t size) {
    TRY;
    return hip::GetHipDispatchTable()->hipMalloc_fn(ptr, size);
    CATCH;
  }
  ```

The `.inc` files are build artifacts: building `amdhip64` generates them in
the build tree (`hip_api_trace_add_source()`), so clr builds need Python with
PyYAML.

```yaml
HipDispatchTable:
- hipApiName                       # a slot, named after an API function
- hipChooseDevice:
    implementation: hipChooseDeviceR0600   # the hip:: function that fills the slot
- hipExtHostAlloc:
    empty: true                    # phased out (PhasedOut.yaml): the slot stays, null
- hipGraphNodeGetParams
```

A slot's type is its function's signature (no default arguments); `<api>_spt`
slots are the per-thread default stream variants of the APIs marked
`per_thread_stream` (see [Functions](#functions)). An empty slot keeps the layout of a table
after its API was phased out: the API stays in the spec, in a file marked
`phased_out: true` (`PhasedOut.yaml`), which no header declares and the
runtime does not export. `HipToolsDispatchTable` (callbacks between the
runtime and the tools, which are not API functions) is written by hand in
clr's `hip/amd_detail/hip_api_trace_extra.hpp`, which the generated header
includes.

Every slot of the runtime and compiler tables but an empty one has an exported
function that calls it, named after the function implementing the slot:
`hipChooseDeviceR0600` calls the `hipChooseDevice` slot. (The tools table has
no entry points.)

Tables have no versions of their own: tools are generated from the same specs
(see `docs/rfcs/hip-api-spec.md`), and check a slot's offset against the
table's `size` at run time. The version macros of the former header
(`HIP_RUNTIME_API_TABLE_STEP_VERSION`, ...) stay, frozen at their last values,
for compatibility: the generator emits them.

rocprofiler-sdk traces the HIP API through the tables: its HIP API files are
generated from the same spec (`hipapigen.py rocprofiler`). Its installed
headers, `hip/runtime_api_id.h`, `hip/compiler_api_id.h` (the API IDs, slot
indices), `hip/api_args.h` (the argument structs) and `cxx/hip_enum_string.hpp`
(the enum labels), are checked in; rocprofiler-sdk builds regenerate them when
the spec changes (`hip_rocprofiler_generate()`), and so does the
`hipapigen-rocprofiler` pre-commit hook. The per-API tracing definitions and ABI
checks it compiles (`hip_api_info.inc`, `hip_abi.inc`) are generated in its
build tree (`hip_rocprofiler_add_sources()`).

The tables are ABI: **only append slots**; never reorder, remove or change
existing slots. The `HIP_ENFORCE_ABI` checks in clr's `hip_api_trace.cpp` are
written by hand on purpose, as the independent record of the layout: after
adding slots, add their checks there. HRR derives its archive structs from the
generated header; regenerate them too (`projects/hrr/tools/gen_hrr_api_args.py`).

## Callback IDs

`profiling/hip_api_ids.yaml` lists the HIP API callback IDs (`hip_api_id_t`),
and generates clr's `hip/amd_detail/hip_prof_str.h`: for each traced API, its
ID, name, argument struct (`hip_api_data_t`), the macro that fills the struct
(`INIT_<api>_CB_ARGS_DATA`), and argument printers. Tools built on the HIP
runtime's activity callbacks (roctracer, rocprofiler) use it. It is public,
so it is checked in; clr builds regenerate it when the spec changes
(`hip_prof_str_generate()`), and so does the `hipapigen-prof-str` pre-commit
hook.

```yaml
api: ../hip_runtime_api.yaml             # signatures come from the API spec
ids:
  1: __hipPopCallConfiguration
  2: __hipPushCallConfiguration
  50:                          # reserved: the API was removed
no_id:                         # reported with HIP_API_ID_NONE: not traced
- hipBindTexture
```

IDs are ABI: never change or reuse one; give a new API the next ID. The
implementation of a traced API names its parameters like the spec: the
`INIT_<api>_CB_ARGS_DATA` macro, expanded by `HIP_INIT_API` in the
implementation, reads them by name.

## Exported symbols

The HIP runtime (libamdhip64) exports every function of the HIP API, in the
symbol version that its spec gives (`export`), including the functions only
compiler-generated code calls (`Compiler.yaml`), but the phased-out ones
(`PhasedOut.yaml`), which have no `export`; and the per-thread variant of an
API in the version that `per_thread_stream` gives. The symbols it
exports besides the API (`__hipOnError`, `hipRegisterTracerCallback`, the C++
overloads of `hip_ext.h`) are listed by clr, in
`hipamd/src/amdhip64_exports.yaml`:

```yaml
versions:
  hip_4.2:
    symbols:
    - __hipOnError
    cxx:                         # extern "C++" patterns
    - 'hipExtModuleLaunchKernel*'
  hip_profiler_ext:
    parent: hip_7.2              # a version that is not hip_<major>.<minor>
```

Both generate the library's GNU ld version script (`hipapigen.py exports`).
It is not installed, so it is not checked in: clr builds generate it into
their build tree (`hip_exports_generate()`, `hip_hcc.map`) at configure time,
and again when they change. The `hip_<major>.<minor>` versions form a chain in numeric order, each
inheriting the previous one.

Symbol versions are ABI: never move or remove a symbol; export a new API in
a new version. Every entry point of the dispatch tables (see
[Dispatch tables](#dispatch-tables)) must be exported, by name or by a
pattern; a symbol is exported once. Windows builds still use the
hand-written `src/amdhip.def.in`.

## Consuming the spec from other generators

`hipapi.spec.load_spec()` returns the resolved tree, with all `import` items
inlined. `hipapi.spec.iter_items()` walks it and yields each item with the
tuple of preprocessor conditions that guard it. See `cmd_list` in
`hipapigen.py` for a minimal generator.

## Differences from the former hand-written header

`hip_runtime_api.h` is checked by `verify_header.py` to be equivalent to the
last hand-written version. Their preprocessed code token streams are identical
(except for the `hip_deprecated.h` move below), and they leave the same macros
defined, for C11, C++11, C++17 and HIP. This
holds for `HIP_TARGET_API_VERSION` 500 to 800, `HIP_ABI_IMPL`,
`__HIP_DISABLE_CPP_FUNCTIONS__` and `USE_PROF_API`. The
doxygen text is the same apart from the changes listed below. These changes
were made:

- Zero-argument functions are declared `f(void)`. Previously some were `f()`,
  which in C declares a function without a prototype.
- Declaration specifiers are in a consistent order, e.g.
  `static __host__ inline hipError_t` instead of `static hipError_t __host__ inline`.
- `#ifdef __cplusplus` duplicates that differed only in a default argument
  (`hipEventRecord`) became one declaration using `__dparm`.
- Docs are laid out in a fixed section order (see
  [Documentation](#documentation)); notes, warnings and `@see` come after the
  detailed description. `@return` is spelled `@returns`, `@sa` `@see`.
- `@returns #hipSuccess, #hipErrorX, ...` lists are now `@retval` tables:
  513 functions, 6 of them with per-code conditions taken from text like
  `#hipErrorInvalidValue (bad context, null *ptr)`. Codes listed twice were
  merged (`hipStreamCreate`, `hipEventDestroy`, `hipModuleLoadData`,
  `hipModuleLoadDataEx`). "Note: ..." folded into `@returns` became `@note`
  (`hipDeviceGetCacheConfig`, `hipFuncSetCacheConfig`, `hipKernelSetAttribute`).
- Docs without `@brief` have their first paragraph as the brief (e.g. "Pointer
  attributes"); every type, macro and group brief is an explicit `@brief`.
- Every struct, union and enum has a tag. `hipDeviceArch_t` was an anonymous
  struct and is now `typedef struct hipDeviceArch_t {...} hipDeviceArch_t;`.
- Member docs that were placed on the line *before* the member with `///<` are
  now attached to the right member. This affected
  `hipExternalSemaphoreSignalNodeParams` and `hipExternalSemaphoreWaitNodeParams`,
  where doxygen showed every field's doc shifted by one.
- Plain `//` and `/* */` comments are now YAML comments in the spec. Directive
  comments (`#endif  // __cplusplus`) and "doxygen end X" markers are gone.
- Docs that only repeated a type's name were removed (`hipDeviceArch_t`,
  `hipDeviceProp_t`, `hipDeviceAttribute_t`, `hipLimit_t`, `hipLaunchParams`,
  `hipFunctionLaunchParams`, `hipGraphNodeType`). A doc block that documented
  nothing ("Flags that can be used with hipStreamCreateWithFlags") became a
  YAML comment.
- Doc comments separated from their function by a `// TODO` line or an `#if`
  (`hipInit`, occupancy APIs, C++ `hipMalloc` wrappers) are attached to the
  function.
- Doxygen groups are balanced. `GlobalDefs`, `API` and `StreamO` used to
  straddle `#if` blocks (or the include guard), and a stray `@}` was dropped.
  First definitions use `@defgroup`; continuations use `@addtogroup`.
- `extern "C"`, `#ifdef __cplusplus` blocks, `__dparm` and `__HIP_NODISCARD`
  are generated, so some macro definitions moved (e.g. `__dparm` is defined
  right before the first `extern "C"`). The final `;` in dim3's
  `constexpr dim3(...) : ... {};` (an empty declaration) is gone.
- Deprecation is uniform. ` [Deprecated]` ends the brief of every deprecated
  function (4 lacked it and 2 had it on a parameter instead), and its doc
  ends with the same `@warning This API is deprecated.` (with the message of
  `deprecated`, if any). The hand-written deprecation warnings, which varied
  (21 Context APIs said they are deprecated on the AMD platform, which the
  Context group's documentation explains), are gone. Enumerators, fields and
  macros documented with `@deprecated` are marked `deprecated`. The 4
  deprecated `hipError_t` aliases (`hipErrorMemoryAllocation`, ...) say so in
  their docs; before, it was only a plain `// Deprecated` comment.
- Formatting follows `.clang-format`, produced by the generator.
- The declarations moved to the two generated headers (see [Headers](#headers)).
  `hip_deprecated.h` (`HIP_TARGET_API_VERSION < 600` only) is included after
  the common types instead of in their middle, so `hipDeviceProp_t` is
  declared as `typedef struct hipDeviceProp_tR0000 hipDeviceProp_t;` before
  `hipDeviceProp_tR0000` is defined. `GENERIC_GRID_LAUNCH` is defined by
  `amd_detail/host_defines.h` only.
- What is not API is hand-written and outside the spec, at the same place in
  the preprocessed code: the C++ wrappers (templates such as `hipMalloc<T>`,
  the `hipMallocAsync` overload) in `hip_runtime_api_cxx.h`; the
  `GCC visibility` pragmas and the legacy `HIP_SUCCESS`/`HIP_ERROR_*`
  constants in `hip_runtime_api.h`. `hip_impl::hip_init`, left over from the
  HCC runtime (no longer defined), moved to `hip_runtime_api_cxx.h`.
- The typedefs of the opaque handles (`hipCtx_t`, `hipStream_t`, `hipEvent_t`,
  `hipGraph_t`, ...) are grouped at the top of the AMD declarations.

The other HIP headers whose declarations are generated (see [Headers](#headers))
are checked the same way against their hand-written versions. Their code is the
same, except for:

- `driver_types.h` declares only the driver types that device code uses too
  (arrays, channel formats, resource and texture descriptors): what hiprtc's
  device compilations get. The 24 that only the runtime API uses (copy
  parameters such as `hipMemcpyKind`, `hipPitchedPtr`, `hipExtent`, memory
  locations, `hipFunction_attribute`, `hipPointer_attribute`) are declared by
  `hip_runtime_api.h` (`DriverTypesRuntime.yaml`, still in the `DriverTypes`
  doxygen group), with the `make_hipPitchedPtr`, `make_hipPos` and
  `make_hipExtent` inline helpers. Before, `driver_types.h` declared them
  outside of hiprtc compilations (`#if !defined(__HIPCC_RTC__)`); some of
  them cannot be compiled there.
- `hip_ext.h` declares no C functions: `hipExtModuleLaunchKernel` and
  `hipHccModuleLaunchKernel` are declared with the rest of the `Execution`
  group, by `hip_runtime_api.h` (which `hip_ext.h` includes), so on the AMD
  platform only, like the other runtime functions; and `hip_ext.h` no longer
  re-declares `hipExtLaunchKernel`, which `hip_runtime_api.h` declares too. The
  C++ `hipExtLaunchKernelGGL` template stays in `hip_ext.h`, in the `Execution`
  doxygen group.
- `hip_runtime_prof.h` declares `hipGetCmdName` with C linkage, as the runtime
  defines and exports it; the hand-written header declared it with C++
  linkage, so C++ code could not link to it. It no longer declares
  `hipInitActivityCallback` and `hipEnableActivityCallback`, which the runtime
  does not export.
- Inline helpers are not API (the runtime does not export them): like the C++
  wrappers, they are written by hand, after the generated declarations.
  `make_hipPitchedPtr`, `make_hipPos` and `make_hipExtent` come after
  `hipFunction_attribute` and `hipPointer_attribute` in `driver_types.h`,
  `hipCopyKindIsSDMAExt` after the declarations of `hip_profiler_ext.h`.
- Equivalent spellings: `typedef enum {...} HIPresourcetype, hipResourcetype;`
  became a second typedef; the forward declarations `struct __hip_texture;`
  and `struct __hip_surface;` are gone (the typedefs that follow declare the
  types); `hipCreateChannelDesc` is declared once for C and C++, in an
  `extern "C"` block; the anonymous enums and structs of `hip_profiler_ext.h`
  have tags (`typedef enum HipGpuOpExt {...} HipGpuOpExt;`).
- The generator's documentation, as for `hip_runtime_api.h` (`@brief`,
  `@retval` tables, ` [Deprecated]`).

## Next steps

- Generate the HIP dispatch table (`hip_api_trace.hpp`), `hip_prof_str.h` and
  the HRR argument structs from the spec. Today these come from hand-written
  tables or from parsing the preprocessed header (`hip_prof_gen.py`,
  `gen_hrr_api_args.py`).
- Add semantic metadata that a header cannot express: API IDs, the ABI version
  that introduced an API (to replace `HIP_TARGET_API_VERSION` conditionals),
  per-thread-stream variants, and which pointer parameters are device or host
  memory.
- Move the remaining compiler-portability plumbing to the generator as well:
  `UINT32_BASE`, an `_MSC_VER`-only enum base for `hipError_t`.
