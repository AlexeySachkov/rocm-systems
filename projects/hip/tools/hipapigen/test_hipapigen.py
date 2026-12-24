#!/usr/bin/env python3
# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Tests for the HIP API generator.

Run with: python3 -m unittest projects/hip/tools/hipapigen/test_hipapigen.py
"""

import json
import sys
import tempfile
import unittest
from pathlib import Path

TOOL_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOL_DIR))

import hipapigen  # noqa: E402
import verify_header  # noqa: E402
from hipapi import (
    api_trace,
    ctok,
    docs,
    emit_header,
    exports,
    prof_str,
    pt_api,
    spec,
    trace_config,
)  # noqa: E402

HIP_DIR = TOOL_DIR.parents[1]
SPEC = HIP_DIR / "api" / "hip_runtime_api.yaml"
MIRROR_DIR = HIP_DIR.parents[1] / "runtimes" / "api-headers" / "include" / "hip"
AMD_DETAIL = HIP_DIR.parent / "clr" / "hipamd" / "include" / "hip" / "amd_detail"
# The headers generated from the specs, as CMake (HipApiHeaders.cmake) and the
# pre-commit hook generate them.
HEADER_COMMANDS = [
    [str(SPEC), "--shared-output", str(MIRROR_DIR / "hip_runtime_api_types.h"),
     "-o", str(MIRROR_DIR / "hip_runtime_api_decls.h")]
    + [f"--part={stem}={MIRROR_DIR / name}" for stem, name in (
        ("LinkerTypes", "linker_types_decls.h"), ("Deprecated", "hip_deprecated_decls.h"),
        ("DriverTypes", "driver_types_decls.h"), ("TextureTypes", "texture_types_decls.h"),
        ("SurfaceTypes", "surface_types_decls.h"), ("LibraryTypes", "library_types_decls.h"),
        ("Ext", "hip_ext_decls.h"))]
    + [f"--part={stem}={AMD_DETAIL / name}" for stem, name in (
        ("ChannelDescriptor", "amd_channel_descriptor_decls.h"),
        ("GLInterop", "amd_hip_gl_interop_decls.h"),
        ("ProfilerExt", "hip_profiler_ext_decls.h"),
        ("RuntimeProf", "hip_runtime_prof_decls.h"),
        ("Debugger", "amd_hip_runtime_decls.h"))],
    [str(HIP_DIR / "api" / "hiprtc.yaml"), "-o", str(MIRROR_DIR / "hiprtc_decls.h")],
]  # fmt: skip


def save_spec(path: Path, data: dict) -> None:
    """Writes an in-memory spec: the top-level file imports one file per item."""
    imports = []
    for i, item in enumerate(data["items"]):
        name = f"{path.stem}_{i}.yaml"
        (path.parent / name).write_text(spec.dump_yaml(item))
        imports.append({"import": name})
    path.write_text(spec.dump_yaml({**data, "items": imports}))


def emit(api: dict, name: str = "t") -> str:
    """The whole API of an in-memory spec in one header."""
    return emit_header.generate_header(api, name, "x.h")


class CheckedInFilesTest(unittest.TestCase):
    def test_headers_are_up_to_date(self):
        for args in HEADER_COMMANDS:
            self.assertEqual(
                hipapigen.main(["header", *args, "--check"]),
                0,
                "a generated header is stale: run hipapigen.py header",
            )

    def test_spec_has_no_language_plumbing(self):
        """C/C++ compatibility is the generator's job, not part of the API."""
        for path in [SPEC, *sorted((SPEC.parent / "hip_runtime_api").glob("*.yaml"))]:
            text = path.read_text()
            for word in ("__cplusplus", 'extern "C"', "__dparm"):
                self.assertNotIn(word, text, f"{path.name} mentions {word}")

    def test_spec_is_split_per_group(self):
        files = {p.name for p in (SPEC.parent / "hip_runtime_api").glob("*.yaml")}
        self.assertTrue(
            {"Memory.yaml", "Texture.yaml", "Device.yaml", "Graph.yaml"} <= files
        )

    def test_only_the_top_level_file_imports(self):
        top = spec._load_yaml(SPEC)
        self.assertTrue(all(set(item) == {"import"} for item in top["items"]))
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "a.yaml").write_text("group: A\nitems:\n- import: b.yaml\n")
            (root / "b.yaml").write_text("typedef: T\ntype: int\n")
            (root / "top.yaml").write_text("items:\n- import: a.yaml\n")
            with self.assertRaisesRegex(
                spec.SpecError, "only the top-level file imports"
            ):
                spec.load_spec(root / "top.yaml")
            for top in (
                "items:\n- typedef: T\n  type: int\n",
                "items:\n- if: X\n  then:\n  - import: b.yaml\n",
            ):
                (root / "top.yaml").write_text(top)
                with self.assertRaisesRegex(spec.SpecError, "only imports"):
                    spec.load_spec(root / "top.yaml")

    def test_api_list(self):
        api = spec.load_spec(SPEC)
        names = {
            it["function"]
            for it, _ in spec.iter_items(api["items"])
            if "function" in it
        }
        self.assertIn("hipMalloc", names)
        self.assertIn("hipGraphLaunch", names)
        self.assertGreater(len(names), 500)


class SpecTest(unittest.TestCase):
    def _spec(self, items):
        return {"items": items}

    def test_integer_literals_keep_their_spelling(self):
        item = {"enum": "hipE", "enumerators": {
            n: {"value": v} for n, v in
            [("A", "0x80000000"), ("B", "010"), ("C", "-2"), ("D", "1 << 3"),
             ("E", "0x1ULL"), ("F", "NULL")]
        }}  # fmt: skip
        text = spec.dump_yaml(item)
        for unquoted in ("0x80000000", "010", "-2", "1 << 3"):
            self.assertIn(f"value: {unquoted}\n", text)
        self.assertIn("value: 0x1ULL\n", text)
        self.assertIn("value: 'NULL'\n", text)
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "x.yaml"
            save_spec(path, {"items": [item]})
            loaded = spec.load_spec(path)["items"][0]
        self.assertEqual(loaded, item)

    def test_unknown_key_rejected(self):
        with self.assertRaises(spec.SpecError):
            spec.validate_items([{"function": "f", "colour": "red"}], "t")

    def test_params_shape(self):
        for params in ([{"name": "a", "type": "int"}], {"a": {"dir": "in"}}, {"1a": {"type": "int"}},
                       {"a": {"type": "int", "name": "a"}}, {"a": None}):  # fmt: skip
            with self.assertRaises(spec.SpecError, msg=params):
                spec.validate_items([{"function": "f", "params": params}], "t")
        item = {
            "function": "f",
            "params": {"b": {"type": "int"}, "a": {"type": "char*"}},
        }
        self.assertEqual(
            spec.params_of(item),
            [{"name": "b", "type": "int"}, {"name": "a", "type": "char*"}],
        )

    def test_bad_param_direction_rejected(self):
        with self.assertRaises(spec.SpecError):
            spec.validate_items(
                [
                    {
                        "function": "f",
                        "params": {"a": {"type": "int", "dir": "up"}},
                    }
                ],
                "t",
            )

    def test_function_emission(self):
        item = {
            "function": "hipFoo",
            "deprecated": True,
            "params": {
                "ptr": {"type": "void**", "dir": "out", "doc": "Returned pointer"},
                "cb": {"type": "void (*)(void* data)", "dir": "in"},
                "flags": {"type": "unsigned int", "default": "0"},
            },
            "doc": "Does foo.",
            "doxygen": {"returns": "#hipSuccess"},
        }
        text = emit(self._spec([item]), "test.yaml")
        self.assertIn(
            "/**\n * @brief Does foo. [Deprecated]\n *\n * @param [out] ptr Returned pointer\n"
            " * @param [in] cb\n *\n * @returns #hipSuccess\n */\n"
            "HIP_DEPRECATED(HIP_DEPRECATED_MSG)\n"
            "hipError_t hipFoo(void** ptr, void (*cb)(void* data), unsigned int flags __dparm(0));\n",
            text,
        )

    def test_group_continuation_uses_addtogroup(self):
        fn = {"function": "hipFoo", "params": {"x": {"type": "int", "default": 0}}}
        text = emit(
            self._spec(
                [
                    {"group": "G", "title": "Group", "items": [fn]},
                    {"group": "G", "doxygen": {"ingroup": "P"}, "items": [dict(fn)]},
                ]
            ),
            "t",
        )
        self.assertIn("/**\n * @defgroup G Group\n * @{\n */", text)
        self.assertIn("/**\n * @addtogroup G\n * @{\n * @ingroup P\n */", text)
        # A continuation repeats the title, if it has one.
        text = emit(self._spec([{"group": "G", "title": "Group", "items": [fn]},
                                {"group": "G", "title": "Group", "items": [dict(fn)]}]))  # fmt: skip
        self.assertIn("/**\n * @addtogroup G Group\n * @{\n */", text)
        self.assertEqual(text.count("#define __dparm(x) = x"), 1)

    def test_aggregate_naming(self):
        fields = {"x": {"type": "int"}}
        enumerators = {"A": {"value": "0"}, "B": None}
        text = emit(
            self._spec(
                [
                    {"struct": "hipFoo", "fields": fields},
                    {
                        "struct": "hipBar_st",
                        "public_name": "hipBar_t",
                        "fields": fields,
                    },
                    {"enum": "hipBaz", "c_typedef": False, "enumerators": enumerators},
                ]
            ),
            "t",
        )
        self.assertIn("typedef struct hipFoo {\n  int x;\n} hipFoo;", text)
        self.assertIn("typedef struct hipBar_st {\n  int x;\n} hipBar_t;", text)
        self.assertIn("enum hipBaz {\n  A = 0,\n  B\n};", text)

    def test_enumerators_yaml_shape(self):
        item = {
            "enum": "hipE",
            "enumerators": {
                "hipA": {"value": "0", "doc": "First.", "__notes__": ["Deprecated"]},
                "hipB": None,
                "hipC": {"__notes__": ["Only a note"]},
            },
        }
        self.assertEqual(
            spec.dump_yaml(item),
            "enum: hipE\nenumerators:\n  # Deprecated\n  hipA:\n    value: 0\n"
            "    doc: First.\n  hipB:\n  # Only a note\n  hipC:\n",
        )

    def test_bad_enumerator_rejected(self):
        for enumerators in ([{"name": "A"}], {"A": {"name": "A"}}, {"A": 1}):
            with self.assertRaises(spec.SpecError):
                spec.validate_items([{"enum": "E", "enumerators": enumerators}], "t")

    def test_nested_fields(self):
        item = {
            "struct": "hipS",
            "fields": {
                "kind": {"type": "int", "doc": "Kind."},
                "union": {"a": {"type": "int"}, "b": {"type": "float", "doc": "B."}},
                "ext": {
                    "struct": "hipExt_st",
                    "fields": {"w": {"type": "unsigned int"}},
                },
                "anon": {"struct": {"v": {"type": "int"}}},
                "pad": {"type": "char[8 - sizeof(int)]"},
                "grid": {"type": "int[2][3]"},
            },
        }
        spec.validate_items([item], "t")
        text = emit({"items": [item]}, "t")
        self.assertIn(
            "typedef struct hipS {\n"
            "  int kind;  ///< Kind.\n"
            "  union {\n"
            "    int a;\n"
            "    float b;  ///< B.\n"
            "  };\n"
            "  struct hipExt_st {\n"
            "    unsigned int w;\n"
            "  } ext;\n"
            "  struct {\n"
            "    int v;\n"
            "  } anon;\n"
            "  char pad[8 - sizeof(int)];\n"
            "  int grid[2][3];\n"
            "} hipS;",
            text,
        )
        names = [f["name"] for f in spec.fields_of(item)]
        self.assertEqual(names, ["kind", None, "ext", "anon", "pad", "grid"])
        # A nested type is named by `struct`, with its `fields` next to it.
        for bad in (
            {"tag": "hipExt_st", "struct": {"w": {"type": "int"}}},
            {"struct": "hipExt_st"},
            {"struct": {"w": {"type": "int"}}, "fields": {}},
        ):
            with self.assertRaises(spec.SpecError, msg=bad):
                spec.validate_items([{"struct": "S", "fields": {"ext": bad}}], "t")
        # public_name is the typedef name, when it differs.
        for bad in (
            {"struct": "S", "public_name": "S", "fields": {}},
            {"struct": "S_st", "public_name": "S", "c_typedef": False, "fields": {}},
        ):
            with self.assertRaises(spec.SpecError, msg=bad):
                spec.validate_items([bad], "t")
        # Array types also work for typedefs; `array` is not a key.
        text = emit({"items": [{"typedef": "hipBytes_t", "type": "unsigned char[16]"}]})
        self.assertIn("typedef unsigned char hipBytes_t[16];", text)
        with self.assertRaises(spec.SpecError):
            spec.validate_items(
                [{"struct": "S", "fields": {"a": {"type": "int", "array": "[2]"}}}], "t"
            )

    def test_bad_fields_rejected(self):
        for fields in (
            [{"name": "x", "type": "int"}],
            {"x": {"doc": "no type"}},
            {"x": {"type": "int", "struct": {}}},
            {"x": {"struct": {}, "union": {}}},
            {"1x": {"type": "int"}},
        ):
            with self.assertRaises(spec.SpecError, msg=fields):
                spec.validate_items([{"struct": "S", "fields": fields}], "t")

    def test_duplicate_keys_rejected(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "x.yaml"
            (Path(tmp) / "e.yaml").write_text(
                "enum: E\nenumerators:\n  A:\n  B:\n  A:\n"
            )
            path.write_text("items:\n- import: e.yaml\n")
            with self.assertRaisesRegex(spec.SpecError, "duplicate key 'A'"):
                spec.load_spec(path)

    def test_unnamed_struct_rejected(self):
        with self.assertRaises(spec.SpecError):
            spec.validate_items([{"struct": None, "fields": {}}], "t")

    def test_zero_params_emit_void(self):
        text = emit(self._spec([{"function": "hipBar"}]), "t")
        self.assertIn("hipError_t hipBar(void);", text)

    def test_long_signature_wraps_like_clang_format(self):
        params = {f"argument{i}": {"type": "size_t"} for i in range(8)}
        text = emit(
            self._spec([{"function": "hipSomeLongFunctionName", "params": params}]), "t"
        )
        lines = [l for l in text.split("\n") if "argument" in l]
        self.assertGreater(len(lines), 1)
        self.assertTrue(all(len(l) <= 100 for l in lines))
        indent = " " * len("hipError_t hipSomeLongFunctionName(")
        self.assertTrue(all(l.startswith(indent + "size_t") for l in lines[1:]))


TRACE_SPEC = SPEC.parent / "dispatch" / "hip_api_trace.yaml"
CLR_DIR = HIP_DIR.parent / "clr" / "hipamd"


class ApiTraceTest(unittest.TestCase):
    def test_header_is_up_to_date(self):
        data, tables = api_trace.load(TRACE_SPEC)
        name = "projects/hip/api/dispatch/hip_api_trace.yaml"
        header = CLR_DIR / "include" / "hip" / "amd_detail" / "hip_api_trace.hpp"
        self.assertEqual(
            api_trace.generate_header(data, tables, name), header.read_text()
        )
        # The dispatch table code and the entry points are build artifacts; they
        # must generate.
        source = api_trace.generate_source(data, tables, name)
        self.assertEqual(source.count("void UpdateDispatchTable("), len(tables))
        entry = api_trace.generate_entry_points(data, tables, name)
        self.assertIn(
            "HIP_PUBLIC_API hipError_t hipMalloc(void** ptr, size_t size) {", entry
        )
        self.assertIn("HIP_PUBLIC_API hipError_t hipChooseDeviceR0600(", entry)
        self.assertNotIn("__hipReportDevices", entry)  # tools table: no entry points

    def _load(self, tables, functions=None):
        with tempfile.TemporaryDirectory() as tmp:
            api = {"items": [
                {"enum": "hipError_t", "enumerators": {"hipSuccess": {"value": 0}}},
                {"function": "hipA", "per_thread_stream": True,
                 "params": {"p": {"type": "int", "default": 1}}},
                {"function": "hipB_R1", "return_type": "const char*", "params": {}},
            ]}  # fmt: skip
            save_spec(Path(tmp) / "api.yaml", api)
            data = {"api": "api.yaml", "tables": tables}
            if functions:
                data["functions"] = functions
            (Path(tmp) / "t.yaml").write_text(spec.dump_yaml(data))
            return api_trace.load(Path(tmp) / "t.yaml")

    def test_generation(self):
        data, tables = self._load(
            {"T": {"doc": "Test table", "version": "T_TABLE", "major": 0, "steps": {
                0: {"hipA": None, "hipA_spt": None, "hipB": {"implementation": "hipB_R1"}},
                1: {"hipGone": {"implemented": False, "doc": "Provided by tools."}},
            }}},
            functions={"hipGone": {"return_type": "void", "params": {}}},
        )  # fmt: skip
        header = api_trace.generate_header(data, tables, "t")
        self.assertIn("#define T_TABLE_STEP_VERSION 1", header)
        # Slot types have no default arguments; _spt takes its base's signature.
        self.assertIn("typedef hipError_t (*t_hipA)(int p);", header)
        self.assertIn("typedef hipError_t (*t_hipA_spt)(int p);", header)
        self.assertIn("typedef const char* (*t_hipB)(void);", header)
        self.assertIn(
            "  size_t size;\n  // T_TABLE_STEP_VERSION == 0\n  t_hipA hipA_fn;\n",
            header,
        )
        self.assertIn(
            "  // T_TABLE_STEP_VERSION == 1\n  // Provided by tools.\n  t_hipGone hipGone_fn;",
            header,
        )
        source = api_trace.generate_source(data, tables, "t")
        self.assertIn("hipError_t hipA_spt(int p);", source)
        # No entry points unless the table has them.
        self.assertNotIn(
            "HIP_PUBLIC_API", api_trace.generate_entry_points(data, tables, "t")
        )
        self.assertIn("table->hipB_fn = hip::hipB_R1;", source)
        self.assertIn("table->hipGone_fn = nullptr;", source)

    def test_entry_points(self):
        data, tables = self._load(
            {"T": {"version": "T_TABLE", "major": 0, "entry_points": True, "steps": {
                0: {"hipA": None, "hipB": {"implementation": "hipB_R1", "entry_point": "hipB_R1"},
                    "hipGone": {"implemented": False}},
            }}},
            functions={"hipGone": {"return_type": "void", "params": {}}},
        )  # fmt: skip
        entry = api_trace.generate_entry_points(data, tables, "t")
        self.assertIn(
            "HIP_PUBLIC_API hipError_t hipA(int p) {\n"
            "  TRY;\n"
            "  return hip::GetT()->hipA_fn(p);\n"
            "  CATCH;\n"
            "}\n",
            entry,
        )
        # The exported function that calls a slot may be named differently;
        # other return types return a value on exceptions.
        self.assertIn(
            "HIP_PUBLIC_API const char* hipB_R1(void) {\n"
            "  TRY;\n"
            "  return hip::GetT()->hipB_fn();\n"
            "  CATCHRET(const char*);\n"
            "}\n",
            entry,
        )
        self.assertNotIn("hipGone", entry)  # unimplemented slot

    def test_errors(self):
        cases = [
            {"T": {"version": "T", "major": 0, "steps": {0: {"hipNope": None}}}},
            {"T": {"version": "T", "major": 0, "steps": {0: {"hipA": None}, 2: {}}}},
            {
                "T": {
                    "version": "T",
                    "major": 0,
                    "steps": {0: {"hipA": None}, 1: {"hipA": None}},
                }
            },
            {"T": {"version": "T", "major": 0, "steps": {0: {"hipA": {"impl": "x"}}}}},
            # A per-thread default stream variant of an API without one.
            {"T": {"version": "T", "major": 0, "steps": {0: {"hipB_R1_spt": None}}}},
            # entry_point without entry points, or with a different signature.
            {
                "T": {
                    "version": "T",
                    "major": 0,
                    "steps": {0: {"hipA": {"entry_point": "hipA"}}},
                }
            },
            {
                "T": {
                    "version": "T",
                    "major": 0,
                    "entry_points": True,
                    "steps": {0: {"hipA": {"entry_point": "hipB_R1"}}},
                }
            },
        ]
        for tables in cases:
            with self.assertRaises(spec.SpecError, msg=tables):
                self._load(tables)


class ProfStrTest(unittest.TestCase):
    """hip_prof_str.h from the HIP API callback ID spec."""

    def test_header_is_up_to_date(self):
        path = SPEC.parent / "profiling" / "hip_api_ids.yaml"
        apis, reserved, no_id = prof_str.load(path)
        header = CLR_DIR / "include" / "hip" / "amd_detail" / "hip_prof_str.h"
        text = prof_str.generate(
            apis, reserved, no_id, "projects/hip/api/profiling/hip_api_ids.yaml"
        )
        self.assertEqual(text, header.read_text())

    def _load(self, ids, no_id=()):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            save_spec(root / "api.yaml", {"items": [
                {"enum": "hipError_t", "enumerators": {"hipSuccess": {"value": 0}}},
                {"define": "hipAlias_t", "value": "hipReal_t"},
                {"function": "hipA", "params": {"p": {"type": "int*"}, "s": {"type": "const char*"}}},
                {"function": "hipB", "params": {"x": {"type": "hipAlias_t"}, "n": {"type": "uint32_t"}}},
            ]})  # fmt: skip
            (root / "d.yaml").write_text(
                spec.dump_yaml({"api": "api.yaml", "tables": {}})
            )
            text = "dispatch: d.yaml\nids:\n"
            text += "".join(f"  {k}: {v or ''}\n" for k, v in ids.items())
            if no_id:
                text += "no_id:\n" + "".join(f"- {n}\n" for n in no_id)
            (root / "ids.yaml").write_text(text)
            return prof_str.load(root / "ids.yaml")

    def test_generation(self):
        apis, reserved, no_id = self._load({1: "hipB", 2: None, 3: "hipA"}, ["hipC"])
        self.assertEqual(reserved, [2])
        text = prof_str.generate(apis, reserved, no_id, "t")
        self.assertIn(
            "  HIP_API_ID_hipB = 1,\n  HIP_API_ID_RESERVED_2 = 2,\n  HIP_API_ID_hipA = 3,\n"
            "  HIP_API_ID_LAST = 3,\n",
            text,
        )
        self.assertIn("  HIP_API_ID_hipC = HIP_API_ID_NONE,\n", text)
        # Pointers get a copy of the pointee; macro aliases and uint32_t are spelled out.
        self.assertIn("      int* p;\n      int p__val;\n      const char* s;\n", text)
        self.assertIn("      hipReal_t x;\n      unsigned int n;\n", text)
        # The implementation's parameters have the spec's names.
        self.assertIn("  cb_data.args.hipA.p = (int*)p; \\\n", text)
        self.assertIn("  cb_data.args.hipA.s = (s) ? strdup(s) : NULL; \\\n", text)
        self.assertIn("#define INIT_hipC_CB_ARGS_DATA(cb_data) {};\n", text)

    def test_errors(self):
        for ids, no_id in (
            ({1: "hipA", 3: "hipB"}, ()),  # gap
            ({1: "hipA", 2: "hipA"}, ()),  # two IDs
            ({1: "hipA"}, ["hipA"]),  # ID and no_id
            ({1: "hipNope"}, ()),  # unknown API
        ):
            with self.assertRaises(spec.SpecError, msg=(ids, no_id)):
                self._load(ids, no_id)


class PerThreadStreamTest(unittest.TestCase):
    """amd_hip_runtime_pt_api.h: the per-thread default stream variants."""

    def test_header_is_up_to_date(self):
        header = CLR_DIR / "include" / "hip" / "amd_detail" / "amd_hip_runtime_pt_api.h"
        text = pt_api.generate(
            spec.load_spec(SPEC), "projects/hip/api/hip_runtime_api.yaml"
        )
        self.assertEqual(text, header.read_text())

    def test_generation(self):
        api = {"items": [
            {"group": "S", "title": "Streams", "items": [
                {"function": "hipCopy", "per_thread_stream": True, "params": {
                    "n": {"type": "size_t", "default": 0},
                    "stream": {"type": "hipStream_t", "default": 0}}},
                {"function": "hipOld", "per_thread_stream": True, "deprecated": True,
                 "params": {"stream": {"type": "hipStream_t"}}},
                {"function": "hipOther", "params": {"stream": {"type": "hipStream_t"}}},
            ]},
        ]}  # fmt: skip
        text = pt_api.generate(api, "t")
        self.assertIn("// Streams\n#define hipCopy __HIP_API_SPT(hipCopy)\n", text)
        # The stream that defaults to the legacy default stream defaults to the
        # per-thread one; other defaults are the API's.
        self.assertIn(
            "hipError_t hipCopy_spt(size_t n __dparm(0), hipStream_t stream __dparm(hipStreamPerThread));",
            text,
        )
        self.assertIn(
            "HIP_DEPRECATED(HIP_DEPRECATED_MSG)\nhipError_t hipOld_spt(hipStream_t stream);",
            text,
        )
        self.assertNotIn("hipOther", text)
        with self.assertRaises(spec.SpecError):
            spec.validate_items([{"function": "f", "per_thread_stream": "yes"}], "t")


class ExportsTest(unittest.TestCase):
    """hip_hcc.map.in from the specs (`export`) and clr's other exports."""

    def test_map_is_up_to_date(self):
        extra = CLR_DIR / "src" / "amdhip64_exports.yaml"
        text = exports.generate_map(
            exports.load(SPEC.parent / "dispatch" / "hip_api_trace.yaml", extra),
            "projects/clr/hipamd/src/amdhip64_exports.yaml",
        )
        self.assertEqual(text, (CLR_DIR / "src" / "hip_hcc.map.in").read_text())

    def test_every_api_function_is_exported(self):
        api = spec.load_spec(SPEC)
        for item, _ in spec.iter_items(api["items"]):
            if "function" in item and "body" not in item:
                self.assertIn("export", item, item["function"])

    def _load(self, extra_yaml, b=None, pts=None, d_export=None):
        b = {"export": "hip_2.0"} if b is None else b
        pts = {"export": "hip_10.0"} if pts is None else pts
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            save_spec(root / "api.yaml", {"items": [
                {"enum": "hipError_t", "enumerators": {"hipSuccess": {"value": 0}}},
                {"function": "hipA", "export": "hip_1.0", "per_thread_stream": pts},
                {"function": "hipB", **b},
            ]})  # fmt: skip
            tables = {"T": {"version": "T", "major": 0, "entry_points": True,
                            "steps": {0: {"hipA": None, "hipB": None, "hipD": None}}}}  # fmt: skip
            functions = {"hipD": {"export": d_export} if d_export else {}}
            (root / "d.yaml").write_text(
                spec.dump_yaml(
                    {"api": "api.yaml", "functions": functions, "tables": tables}
                )
            )
            (root / "e.yaml").write_text("versions:\n" + extra_yaml)
            return exports.load(root / "d.yaml", root / "e.yaml")

    def test_generation(self):
        versions = self._load(
            "  hip_1.0:\n    symbols: [other]\n"
            "  hip_ext:\n    parent: hip_1.0\n    symbols: [hipExt]\n"
            "  hip_2.0:\n    cxx: ['hipD*']\n",
        )
        self.assertEqual(
            [(v.name, v.parent) for v in versions],
            [("hip_1.0", None), ("hip_ext", "hip_1.0"), ("hip_2.0", "hip_1.0"),
             ("hip_10.0", "hip_2.0")],
        )  # fmt: skip
        text = exports.generate_map(versions, "t")
        self.assertIn(
            "hip_1.0 {\nglobal:\n    hipA;\n    other;\nlocal:\n    *;\n};\n", text
        )
        self.assertIn("local:\n    *;\n} hip_1.0;\n\nhip_2.0 {", text)
        self.assertIn('    hipB;\n    extern "C++" {\n    hipD*;\n    };\n', text)
        self.assertIn("hip_10.0 {\nglobal:\n    hipA_spt;\n", text)
        self.assertTrue(text.endswith("} hip_2.0;\n"))
        # A function of the dispatch table spec is exported if it has `export`.
        versions = self._load("", d_export="hip_1.0")
        self.assertIn("hipD", versions[0].symbols)

    def test_errors(self):
        for extra_yaml, kwargs in (
            ("", {}),  # the entry point hipD is not exported
            ("  hip_1.0:\n    symbols: [hipD]\n", {"b": {}}),  # hipB has no export
            ("  hip_1.0:\n    symbols: [hipD]\n", {"pts": True}),  # nor hipA_spt
            ("  hip_1.0:\n    symbols: [hipD, hipB]\n", {}),  # hipB in two versions
            ("  hip_1.0:\n    parent: hip_0.9\n    symbols: [hipD]\n", {}),
            ("  hip_ext:\n    symbols: [hipD]\n", {}),  # no parent
            ("  hip_ext:\n    parent: hip_9\n    symbols: [hipD]\n", {}),
        ):
            with self.assertRaises(spec.SpecError, msg=(extra_yaml, kwargs)):
                self._load(extra_yaml, **kwargs)


class TraceConfigTest(unittest.TestCase):
    """The configuration of clr's trace probe generator, from the specs."""

    SETTINGS = (
        "version: 1\nprovider: p\noutput_name: o\nincludes: [x.h]\n"
        "tables:\n- {name: T, size_member: size}\n"
    )

    def test_probes_are_up_to_date(self):
        trace_dir = CLR_DIR / "src" / "trace"
        config = trace_config.load(
            SPEC.parent / "dispatch" / "hip_api_trace.yaml",
            trace_dir / "rocm_trace_hip.yaml",
        )
        self.assertEqual(
            trace_config.check_probes(config, trace_dir / "hip_trace_probes.json"), []
        )

    def _load(self, settings_yaml: str, fn_extra: dict | None = None) -> dict:
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            save_spec(root / "api.yaml", {"items": [
                {"enum": "hipError_t", "enumerators": {"hipSuccess": {"value": 0}}},
                {"function": "hipGet", "per_thread_stream": True, "params": {
                    "value": {"type": "int*", "dir": "out"},
                    "count": {"type": "size_t*", "dir": "inout"},
                    "list": {"type": "int*", "dir": "out"},
                    "stream": {"type": "hipStream_t", "dir": "in"}}},
                {"function": "hipName", "return_type": "const char*"},
                {"function": "hipDeviceName", "params": {
                    "name": {"type": "char*", "dir": "out", "text": True},
                    "log": {"type": "char*", "dir": "out", "text": True},
                    "len": {"type": "int"}, **(fn_extra or {})}},
            ]})  # fmt: skip
            tables = {"T": {"version": "T", "major": 0, "steps": {
                0: {"hipGet": None, "hipName": None, "hipDeviceName": None},
                1: {"hipGet_spt": None}}}}  # fmt: skip
            (root / "d.yaml").write_text(
                spec.dump_yaml({"api": "api.yaml", "tables": tables})
            )
            (root / "s.yaml").write_text(self.SETTINGS + settings_yaml)
            return trace_config.load(root / "d.yaml", root / "s.yaml")

    def test_generation(self):
        config = self._load(
            "apis:\n  hipName: {uncapped: [result]}\n"
            "not_recorded:\n  an array: [hipGet.list]\n  not always written:\n"
            "  - hipDeviceName.log\n"
        )
        self.assertEqual(config["version"], 1)
        self.assertEqual(config["tables"], [{"name": "T", "size_member": "size"}])
        self.assertNotIn("not_recorded", config)
        self.assertEqual(
            config["apis"],
            {
                "hipDeviceName": {"out": ["name"], "strings": ["name"]},
                # The variant does not record what its API does not.
                "hipGet": {"out": ["value", "count"]},
                "hipGet_spt": {"out": ["value", "count"]},
                "hipName": {"strings": ["result"], "uncapped": ["result"]},
            },
        )
        text = trace_config.generate(config, "s.yaml", "d.yaml")
        self.assertTrue(text.startswith("# WARNING: This file is generated"))

    def test_errors(self):
        for settings_yaml, error in (
            ("not_recorded:\n  r: [hipGet.stream]\n", "not an output"),
            ("not_recorded:\n  r: [hipGet_spt.list]\n", "name hipGet"),
            ("not_recorded:\n  r: [hipGet.list]\n  s: [hipGet.list]\n", "twice"),
            ("not_recorded:\n  r: [hipGet]\n", "not api.param"),
            ("apis:\n  hipGet: {out: [value]}\n", "come from the HIP API specs"),
            ("apis:\n  hipOther: {uncapped: [x]}\n", "not traced"),
        ):
            with self.assertRaisesRegex(spec.SpecError, error, msg=settings_yaml):
                self._load(settings_yaml)
        with self.assertRaisesRegex(spec.SpecError, "text"):
            self._load("", {"n": {"type": "const char*", "text": True}})

    def test_check_probes(self):
        config = {"apis": {"hipA": {"out": ["x"], "strings": ["result"]}}}
        events = [
            {"api": "hipA", "fields": [
                {"role": "argument", "param": "s", "type": "const char *",
                 "encoding": "String", "capped": True},
                {"role": "result", "param": "result", "type": "const char *",
                 "encoding": "CountedString", "capped": True},
                {"role": "output", "param": "x", "type": "int", "encoding": "Int32"}]},
            {"api": "hipB", "fields": [
                {"role": "argument", "param": "y", "type": "int", "encoding": "Int32"}]},
        ]  # fmt: skip
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "p.json"
            path.write_text(json.dumps({"events": events}))
            self.assertEqual(trace_config.check_probes(config, path), [])
            events[1]["fields"][0]["role"] = "output"
            path.write_text(json.dumps({"events": events}))
            self.assertEqual(trace_config.check_probes(config, path), ["hipB"])


class DeprecationTest(unittest.TestCase):
    def test_rendering(self):
        text = emit({"items": [
                {"group": "G", "title": "Things", "deprecated": True, "items": [
                    {"function": "hipOld", "deprecated": True,
                     "doc": "Old API."},
                    {"function": "hipOld2", "deprecated": "use hipNew instead"},
                ]},
                {"enum": "hipE", "enumerators": {
                    "hipA": {"value": 1, "doc": "A.", "deprecated": True},
                    "hipB": {"deprecated": "Use hipA."}}},
            ]}, "t")  # fmt: skip
        self.assertIn("@defgroup G Things [Deprecated]", text)
        self.assertIn(
            " * @brief Old API. [Deprecated]\n */\nHIP_DEPRECATED(HIP_DEPRECATED_MSG)\n",
            text,
        )
        self.assertIn(
            'HIP_DEPRECATED("use hipNew instead")\nhipError_t hipOld2(void);', text
        )
        self.assertIn("hipA = 1,  ///< A. Deprecated.", text)
        self.assertIn("hipB       ///< Deprecated. Use hipA.", text)
        # The machinery is generated (and used by other HIP headers).
        self.assertIn(
            "#define HIP_DEPRECATED(msg) __attribute__((deprecated(msg)))", text
        )
        self.assertIn("#define HIP_DEPRECATED_MSG", text)

    def test_validation(self):
        for bad in (False, "", 1):
            with self.assertRaises(spec.SpecError):
                spec.validate_items([{"function": "f", "deprecated": bad}], "t")
        with self.assertRaises(spec.SpecError):
            spec.validate_items(
                [{"enum": "E", "enumerators": {"A": {"deprecated": 0}}}], "t"
            )

    def test_spec_uses_deprecated_keys_only(self):
        for path in [SPEC, *sorted((SPEC.parent / "hip_runtime_api").glob("*.yaml"))]:
            text = path.read_text()
            self.assertNotIn("HIP_DEPRECATED", text, path.name)
            self.assertNotIn("[Deprecated]", text, path.name)


class ErrorCodesTest(unittest.TestCase):
    ENUM = {"enum": "hipError_t", "enumerators": {"hipSuccess": {"value": 0},
            "hipErrorInvalidValue": {"value": 1}}}  # fmt: skip

    def _spec(self, returns, return_type=None):
        fn = {"function": "hipF", "doxygen": {"returns": returns}}
        if return_type:
            fn["return_type"] = return_type
        return {"items": [self.ENUM, fn]}

    def _load(self, data):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "x.yaml"
            save_spec(path, data)
            return spec.load_spec(path)

    def test_retval_rendering(self):
        returns = [
            "hipSuccess",
            {"code": "hipErrorInvalidValue", "when": "@p x is negative"},
        ]
        text = emit(self._load(self._spec(returns)), "t")
        self.assertIn(
            " * @retval #hipSuccess\n * @retval #hipErrorInvalidValue @p x is negative\n",
            text,
        )

    def test_unknown_code_rejected(self):
        for returns in (["hipErrorBogus"], "#hipSuccess, #hipErrorBogus"):
            with self.assertRaisesRegex(spec.SpecError, "hipErrorBogus"):
                self._load(self._spec(returns))

    def test_list_needs_error_enum_return_type(self):
        with self.assertRaisesRegex(spec.SpecError, "not an enum"):
            self._load(self._spec(["hipSuccess"], return_type="const char*"))
        self._load(self._spec("a pointer", return_type="const char*"))

    def test_bad_entries_rejected(self):
        for returns in (
            [],
            ["hipSuccess", "hipSuccess"],
            [{"code": "hipSuccess", "if": "x"}],
        ):
            with self.assertRaises(spec.SpecError, msg=returns):
                self._load(self._spec(returns))


class PartsTest(unittest.TestCase):
    """header --part: spec files in headers of their own; compiler ABI in none."""

    def test_parts(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            files = {
                "Types": {"section": "Types", "shared": True, "items": [
                    {"enum": "hipError_t", "enumerators": {"hipSuccess": {"value": 0}}}]},
                "Driver": {"section": "Driver types", "doc": "Driver types.", "items": [
                    {"typedef": "hipDeviceptr_t", "type": "void*"},
                    {"struct": "hipPos", "host_only": True, "fields": {"x": {"type": "size_t"}}},
                    {"function": "make_hipPos", "host_only": True, "specifiers": ["static", "inline"],
                     "return_type": "hipPos", "body": "hipPos p = {0};\nreturn p;"}]},
                "API": {"group": "API", "items": [
                    {"function": "hipA", "params": {"p": {"type": "int", "default": 1}}}]},
                "Compiler": {"section": "Compiler ABI", "compiler_abi": True, "items": [
                    {"function": "__hipRegisterThing", "return_type": "void"}]},
            }  # fmt: skip
            for name, item in files.items():
                (root / f"{name}.yaml").write_text(spec.dump_yaml(item))
            (root / "top.yaml").write_text(
                "items:\n" + "".join(f"- import: {n}.yaml\n" for n in files)
            )
            out = {n: root / f"{n.lower()}.h" for n in ("types", "decls", "driver")}
            args = ["header", str(root / "top.yaml"), "--shared-output", str(out["types"]),
                    "-o", str(out["decls"]), f"--part=Driver={out['driver']}"]  # fmt: skip
            self.assertEqual(hipapigen.main(args), 0)
            texts = {n: p.read_text() for n, p in out.items()}
            self.assertEqual(hipapigen.main(args[:-1] + ["--part=Nope=x.h"]), 2)
        self.assertIn("} hipError_t;", texts["types"])
        self.assertIn(
            "@brief Declarations of the HIP API: Driver types.", texts["driver"]
        )
        # Host-only declarations are left out of hiprtc compilations.
        self.assertIn(
            "typedef void* hipDeviceptr_t;\n\n#if !defined(__HIPCC_RTC__)\n"
            "typedef struct hipPos {",
            texts["driver"],
        )
        self.assertIn(
            "return p;\n}\n#endif  // !defined(__HIPCC_RTC__)\n", texts["driver"]
        )
        # __dparm is defined where a default argument needs it.
        self.assertNotIn("__dparm", texts["driver"] + texts["types"])
        self.assertIn("#define __dparm(x) = x", texts["decls"])
        self.assertNotIn("__hipRegisterThing", "".join(texts.values()))

    def test_anonymous_members_and_size(self):
        item = {"struct": "R", "size": 16, "fields": {
            "flags": {"anonymous": True, "union": {
                "raw": {"type": "uint64_t"},
                "bits": {"anonymous": True, "struct": {
                    "a": {"type": "uint64_t", "bits": 1},
                    "pad": {"anonymous": True, "type": "uint64_t", "bits": 63}}}}},
            "more": {"anonymous": True, "union": {"x": {"type": "uint64_t"}}}}}  # fmt: skip
        spec.validate_items([item], "t")
        text = emit({"items": [item]})
        self.assertIn(
            "typedef struct R {\n  union {\n    uint64_t raw;\n    struct {\n"
            "      uint64_t a : 1;\n      uint64_t : 63;\n    };\n  };\n"
            "  union {\n    uint64_t x;\n  };\n} R;\n#ifdef __cplusplus\n"
            'static_assert(sizeof(R) == 16, "R must be 16 bytes");\n#endif',
            text,
        )
        for bad in (
            {"type": "int", "anonymous": True},
            {"type": "int", "bits": 1, "anonymous": 1},
        ):
            with self.assertRaises(spec.SpecError):
                spec.validate_items([{"struct": "S", "fields": {"f": bad}}], "t")
        with self.assertRaises(spec.SpecError):
            spec.validate_items([{"struct": "S", "size": "big"}], "t")


class VerifyNormalizationTest(unittest.TestCase):
    def test_equivalent_spellings(self):
        def norm(code):
            return verify_header.normalize(code.split())

        self.assertEqual(
            norm("typedef enum E { A } X , Y ;"),
            norm("typedef enum E { A } X ; typedef X Y ;"),
        )
        self.assertEqual(
            norm("struct T ; typedef struct T * P ;"), norm("typedef struct T * P ;")
        )
        self.assertEqual(
            norm('extern "C" S f ( int x , enum K k ) ;'),
            norm('extern "C" { S f ( int x , K k ) ; }'),
        )
        self.assertEqual(
            verify_header.c_linkage(
                'extern "C" { int f ( ) ; static int g ( ) { return h ( ) ; } } int k ( ) ;'.split()
            ),
            {"f"},
        )


class SplitHeadersTest(unittest.TestCase):
    """The declarations shared by all platforms, and the rest, in two headers."""

    SHARED = {"group": "G", "title": "Things", "doc": "Things.", "shared": True, "items": [
        {"enum": "hipError_t", "enumerators": {"hipSuccess": {"value": 0}}},
        {"if": "HIP_TARGET_API_VERSION < 600", "then": [
            {"typedef": "hipOld_t", "type": "int"},
        ]},
    ]}  # fmt: skip
    REST = {"group": "G", "items": [
        {"typedef": "hipAmd_t", "type": "int"},
        {"function": "hipA", "deprecated": True,
         "params": {"p": {"type": "int", "default": 1}}},
    ]}  # fmt: skip

    def test_split(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            # The rest comes first in the spec: the shared header still has
            # all shared declarations.
            (root / "rest.yaml").write_text(spec.dump_yaml(self.REST))
            (root / "shared.yaml").write_text(spec.dump_yaml(self.SHARED))
            (root / "top.yaml").write_text(
                "items:\n- import: shared.yaml\n- import: rest.yaml\n"
            )
            api = spec.load_spec(root / "top.yaml")
        self.assertEqual([f["shared"] for f in api["files"]], [True, False])
        types, rest = emit_header.generate_split_headers(
            api, "t", "x_types.h", "x_decls.h"
        )
        self.assertIn("@file x_types.h", types)
        self.assertIn("#ifndef HIP_INCLUDE_HIP_X_TYPES_H\n", types)
        self.assertIn("#ifndef HIP_INCLUDE_HIP_X_DECLS_H\n", rest)
        for text in ("} hipError_t;", "typedef int hipOld_t;"):
            self.assertIn(text, types)
            self.assertNotIn(text, rest)
        for text in ("hipA(", "typedef int hipAmd_t;"):
            self.assertIn(text, rest)
            self.assertNotIn(text, types)
        # No platform selection: that is hip_runtime_api.h's job.
        self.assertNotIn("__HIP_PLATFORM", types + rest)
        # The second header continues the group, without repeating its docs.
        self.assertIn("@defgroup G Things\n * @{\n * @brief Things.", types)
        self.assertIn("@addtogroup G\n * @{\n */", rest)
        self.assertEqual(rest.count("Things."), 0)
        self.assertIn("int p __dparm(1)", rest)

    def test_shared_is_a_file_property(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            item = {
                "group": "G",
                "items": [{"typedef": "T", "type": "int", "shared": True}],
            }
            (root / "a.yaml").write_text(spec.dump_yaml(item))
            (root / "top.yaml").write_text("items:\n- import: a.yaml\n")
            with self.assertRaises(spec.SpecError):
                spec.load_spec(root / "top.yaml")


class LanguagePlumbingTest(unittest.TestCase):
    def _gen(self, items):
        return emit({"items": items}, "t")

    def test_c_functions_get_c_linkage(self):
        c_fn = {
            "function": "hipFoo",
            "params": {"s": {"type": "int", "default": 0}},
        }
        text = self._gen(
            [
                {"typedef": "hipT", "type": "int"},
                {"group": "G", "title": "G", "items": [c_fn]},
            ]
        )
        self.assertIn(
            '#ifdef __cplusplus\nextern "C" {\n#endif\ntypedef int hipT;', text
        )
        self.assertIn(
            "hipError_t hipFoo(int s __dparm(0));\n#ifdef __cplusplus\n}\n#endif",
            text,
        )
        self.assertEqual(text.count("#define __dparm(x) = x"), 1)
        # Without functions, no extern "C".
        self.assertNotIn('extern "C"', self._gen([{"typedef": "hipT", "type": "int"}]))
        # C++ declarations are not part of the spec (see hip_runtime_api_cxx.h).
        with self.assertRaises(spec.SpecError):
            spec.validate_items([{"function": "init", "namespace": "hip_impl"}], "t")

    def test_overloads_and_templates_are_rejected(self):
        """C++ wrappers are not part of the spec (see hip_runtime_api_cxx.h)."""
        a = {"function": "hipF", "params": {"p": {"type": "void*"}}}
        b = {
            "function": "hipF",
            "params": {"p": {"type": "int"}},
            "specifiers": ["static", "inline"],
            "body": "return hipF((void*)0);",
        }
        with self.assertRaisesRegex(spec.SpecError, "overloads"):
            spec.check_no_overloads([a, b], "t")
        # Versioned alternatives in exclusive branches are not overloads.
        exclusive = {"if": "V >= 2", "then": [dict(b, function="hipG")], "else": [
            {"function": "hipG"}]}  # fmt: skip
        spec.check_no_overloads([exclusive], "t")
        with self.assertRaises(spec.SpecError):
            spec.validate_items([{"function": "hipF", "template": "class T"}], "t")

    def test_includes_and_pragmas_are_rejected(self):
        """They are header implementation details (see hip_runtime_api.h)."""
        for item in ({"include": "<stdint.h>"}, {"pragma": "GCC visibility pop"}):
            with self.assertRaises(spec.SpecError, msg=item):
                spec.validate_items([item], "t")

    def test_nodiscard_enum_and_constructor(self):
        text = self._gen(
            [
                {"enum": "hipError_t", "nodiscard": True, "enumerators": {"hipSuccess": {"value": 0}}},
                {"struct": "dim3", "fields": {"x": {"type": "uint32_t"}},
                 "constructor": {"specifiers": ["constexpr"], "initializers": "x(_x)",
                                 "params": {"_x": {"type": "uint32_t", "default": 1}}}},
            ]
        )  # fmt: skip
        self.assertIn("#define __HIP_NODISCARD [[nodiscard]]", text)
        self.assertIn(
            "typedef enum __HIP_NODISCARD hipError_t {\n  hipSuccess = 0\n} hipError_t;\n"
            "#undef __HIP_NODISCARD",
            text,
        )
        self.assertIn(
            "#ifdef __cplusplus\n  constexpr dim3(uint32_t _x = 1) : x(_x) {}\n#endif\n} dim3;",
            text,
        )


class HelpersTest(unittest.TestCase):
    def test_join_tokens(self):
        for text in (
            "const void*",
            "void (*)(void* userData)",
            "unsigned long long",
            "const T&",
        ):
            self.assertEqual(ctok.join_tokens(ctok.tokenize(text)), text)

    def test_parse_doxygen(self):
        parsed = docs.parse_doxygen(
            "@brief Short.\n\n@param[in] a first\n  continued\n@param [in, out] b second\n"
            "@return #hipSuccess\n\nDetails here.\n\n@note One.\n@note Two\n"
            "  continued.\n@sa hipBar"
        )
        self.assertEqual(parsed["brief"], "Short.")
        self.assertEqual(parsed["returns"], "#hipSuccess")
        self.assertEqual(parsed["details"], "Details here.")
        self.assertEqual(parsed["note"], ["One.", "Two continued."])
        self.assertEqual(parsed["see"], "hipBar")
        self.assertEqual(
            parsed["_params"][0], {"name": "a", "doc": "first continued", "dir": "in"}
        )
        self.assertEqual(parsed["_params"][1]["dir"], "inout")

    def test_first_paragraph_becomes_brief(self):
        parsed = docs.parse_doxygen(
            "Pointer attributes\n\nMore text.\n@code\nx;\n@endcode"
        )
        self.assertEqual(docs.split_doc(parsed), {
            "doc": "Pointer attributes",
            "doxygen": {"details": "More text.\n@code\nx;\n@endcode"},
        })  # fmt: skip

    def test_doc_validation(self):
        bad = [
            {"doc": {"brief": "x"}},
            {"doxygen": {"description": "x"}},
            {"doxygen": {"brief": ["a", "b"]}},
            {"doc": "x", "doxygen": {"brief": "y"}},
            {"doxygen": {}},
        ]
        for extra in bad:
            with self.assertRaises(spec.SpecError, msg=extra):
                spec.validate_items([{"function": "f", **extra}], "t")
        spec.validate_items(
            [
                {
                    "function": "f",
                    "doc": "x",
                    "doxygen": {"note": ["a", "b"]},
                }
            ],
            "t",
        )

    def test_verify_normalization(self):
        a = ctok.code_tokens(
            "static hipError_t __attribute__((host)) inline f(void); enum { A, };"
        )
        b = ctok.code_tokens(
            "static __attribute__((host)) inline hipError_t f(); enum { A };"
        )
        self.assertEqual(verify_header.normalize(a), verify_header.normalize(b))
        c = ctok.code_tokens(
            "template <class T> __attribute__((deprecated)) static int f();"
        )
        d = ctok.code_tokens(
            "__attribute__((deprecated)) template <class T> static int f();"
        )
        self.assertNotEqual(verify_header.normalize(c), verify_header.normalize(d))


if __name__ == "__main__":
    unittest.main()
