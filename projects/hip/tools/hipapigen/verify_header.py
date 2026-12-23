#!/usr/bin/env python3
# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Verifies that the generated HIP headers are equivalent to reference headers.

The generated side is the hand-written headers that include the headers
generated from the spec (hip_runtime_api.h, driver_types.h, ...) plus the
generated headers; the reference side is the former hand-written headers.
Each file is put in an overlay include directory, at its path below
`include/` (e.g. hip/driver_types.h, hip/amd_detail/amd_hip_gl_interop.h),
in front of the source tree's include directories. Each header given with
--headers (default hip/hip_runtime_api.h) is preprocessed on its own.

Checks performed:
  1. Preprocessed code token streams are identical (after a few
     semantics-preserving normalizations, listed in `normalize`), the same
     functions have C linkage, and the same macros (except include guards) are
     left defined, for a matrix of languages (C, C++11, C++17, HIP) and
     configuration macros (HIP_TARGET_API_VERSION, HIP_ABI_IMPL,
     __HIP_DISABLE_CPP_FUNCTIONS__, __HIPCC_RTC__, ...).
  2. Documentation is preserved: the multiset of words in doxygen comments
     matches (plain `//` comments are developer notes and are not generated).
  3. The generated header compiles (C, C++ and HIP host compilation) when
     included through hip/hip_runtime.h.

No ROCm build is needed: headers are used straight from the source tree and a
stub hip_version.h is synthesized.

Example (from the repository root):
    python3 projects/hip/tools/hipapigen/verify_header.py \\
        --reference /tmp/orig/include/hip/hip_runtime_api.h \\
        --generated runtimes/api-headers/include/hip/hip_runtime_api*.h
"""

import argparse
import collections
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from hipapi import ctok  # noqa: E402

HIP_DIR = Path(__file__).resolve().parents[2]
PROJECTS_DIR = HIP_DIR.parent
SOURCE_INCLUDES = [
    HIP_DIR / "include",
    PROJECTS_DIR / "clr" / "hipamd" / "include",
]
HEADER_REL = Path("hip") / "hip_runtime_api.h"


def include_rel(path: Path) -> Path:
    """The path of a header below its include directory (hip/...)."""
    parts = path.resolve().parts
    if "include" not in parts:
        return Path("hip") / path.name
    i = len(parts) - 1 - parts[::-1].index("include")
    return Path(*parts[i + 1 :])


HIP_VERSION_STUB = """\
#ifndef HIP_VERSION_H
#define HIP_VERSION_H
#define HIP_VERSION_MAJOR 9
#define HIP_VERSION_MINOR 0
#define HIP_VERSION_PATCH 0
#define HIP_VERSION_GITHASH "0"
#define HIP_VERSION_BUILD_ID 0
#define HIP_VERSION_BUILD_NAME ""
#define HIP_VERSION (HIP_VERSION_MAJOR * 10000000 + HIP_VERSION_MINOR * 100000 + HIP_VERSION_PATCH)
#endif
"""

LANGS = {
    "c11": ["gcc", "-x", "c", "-std=c11"],
    "c++11": ["g++", "-x", "c++", "-std=c++11"],
    "c++17": ["g++", "-x", "c++", "-std=c++17"],
    "hip": [
        "{clang}",
        "-x",
        "hip",
        "--cuda-host-only",
        "-nogpulib",
        "-nogpuinc",
        "-std=c++17",
    ],
}
DEFINE_SETS = [
    [],
    ["-DHIP_TARGET_API_VERSION=500"],
    ["-DHIP_TARGET_API_VERSION=600"],
    ["-DHIP_TARGET_API_VERSION=700"],
    ["-DHIP_TARGET_API_VERSION=800"],
    ["-DHIP_ABI_IMPL"],
    ["-DHIP_TARGET_API_VERSION=700", "-DHIP_ABI_IMPL"],
    ["-D__HIP_DISABLE_CPP_FUNCTIONS__"],
    ["-DUSE_PROF_API=1"],
    ["-D__HIPCC_RTC__"],
]

SPECIFIERS = {"static", "inline", "extern", "constexpr"}


def find_clang() -> str | None:
    for cand in ("/opt/rocm/llvm/bin/clang", shutil.which("clang")):
        if cand and Path(cand).exists():
            return cand
    return None


# ----------------------------------------------------------------------------
# Token normalization
# ----------------------------------------------------------------------------


def normalize(tokens: list[str]) -> list[str]:
    """Applies semantics-preserving normalizations to a preprocessed token stream.

    - `( void )` parameter lists become `( )` (the generator always emits
      `(void)`, which is the correct prototype form in C).
    - A trailing comma before `}` (enumerator lists) is dropped, and so is the
      empty declaration `;` after a member function body (`) { } ;`).
    - `typedef struct X {...} X;` loses its tag: it declares the same type as
      `typedef struct {...} X;` (the generator always emits the tag).
    - Declaration specifiers and GNU attributes before a declarator are sorted:
      `static hipError_t __host__ inline f(` == `static __host__ inline hipError_t f(`.
    - `typedef enum E {...} A, B;` declares B as `typedef A B;` would.
    - A forward declaration `struct X;` before X's first use is dropped: the
      first use declares X.
    - `struct`, `union` and `enum` before a type name are dropped: in the HIP
      headers the tag and the typedef name are the same type.
    - `extern "C"` (a block or a single declaration) is dropped: which
      functions have C linkage is compared separately (c_linkage).
    """
    out: list[str] = []
    i = 0
    n = len(tokens)
    while i < n:
        t = tokens[i]
        if t == "(" and i + 2 < n and tokens[i + 1] == "void" and tokens[i + 2] == ")":
            if out and re.match(r"[A-Za-z_]\w*$", out[-1]):
                out += ["(", ")"]
                i += 3
                continue
        if t == "," and i + 1 < n and tokens[i + 1] == "}":
            i += 1
            continue
        if t == ";" and out[-3:] == [")", "{", "}"]:
            i += 1
            continue
        out.append(t)
        i += 1
    out = _split_typedef_declarators(out)
    out = _strip_linkage(out)[0]
    out = _drop_forward_declarations(out)
    out = _sort_specifiers(_drop_redundant_tags(out))
    return _drop_elaborated_keywords(out)


_IDENT = re.compile(r"[A-Za-z_]\w*$")


def _split_typedef_declarators(tokens: list[str]) -> list[str]:
    """`typedef K T {...} A, B;` -> `typedef K T {...} A; typedef A B;`."""
    out = list(tokens)
    i = 0
    while i < len(out):
        if (
            out[i] == "typedef"
            and i + 2 < len(out)
            and out[i + 1] in ("struct", "union", "enum")
        ):
            try:
                lbrace = out.index("{", i)
            except ValueError:
                break
            if ";" in out[i:lbrace]:
                i += 1
                continue
            depth = 0
            for j in range(lbrace, len(out)):
                depth += out[j] == "{"
                depth -= out[j] == "}"
                if depth == 0:
                    break
            k = j + 1
            if k + 3 < len(out) and _IDENT.match(out[k]) and out[k + 1] == ",":
                first = out[k]
                names = []
                m = k + 2
                while m < len(out) and out[m] != ";":
                    if out[m] != ",":
                        names.append(out[m])
                    m += 1
                repl = [first, ";"]
                for nm in names:
                    repl += ["typedef", first, nm, ";"]
                out[k : m + 1] = repl
        i += 1
    return out


def _strip_linkage(tokens: list[str]) -> tuple[list[str], set[str]]:
    """Drops `extern "C"`; returns the tokens and the non-static C functions declared."""
    out: list[str] = []
    c_functions: set[str] = set()
    braces: list[bool] = []  # per open brace: is it an extern "C" block
    single: int | None = None  # brace level of a single `extern "C"` declaration
    stmt = 0  # where the current statement starts in `out`
    parens = 0
    named = False  # the statement's declarator was seen
    i = 0
    while i < len(tokens):
        t = tokens[i]
        if t == "extern" and tokens[i + 1 : i + 2] == ['"C"']:
            if tokens[i + 2 : i + 3] == ["{"]:
                braces.append(True)
                i += 3
            else:
                single = len(braces)
                i += 2
            stmt, named = len(out), False
            continue
        if t == "(":
            in_c = single is not None or (braces and all(braces))
            head = out[stmt:]
            if (
                parens == 0
                and not named
                and in_c
                and out
                and _IDENT.match(out[-1])
                and len(head) >= 2
                and head[0] != "typedef"
                and "static" not in head
                and out[-1] not in ("__attribute__", "__declspec", "decltype", "sizeof")
            ):
                c_functions.add(out[-1])
                named = True
            parens += 1
        elif t == ")":
            parens -= 1
        elif t == "{":
            braces.append(False)
        elif t == "}":
            if braces.pop():
                i += 1
                stmt, named = len(out), False
                continue
        out.append(t)
        if t in (";", "{", "}") and parens == 0:
            if t != "{":
                if single is not None and len(braces) == single:
                    single = None
            stmt, named = len(out), False
        i += 1
    return out, c_functions


def c_linkage(tokens: list[str]) -> set[str]:
    return _strip_linkage(_split_typedef_declarators(tokens))[1]


def _drop_forward_declarations(tokens: list[str]) -> list[str]:
    out: list[str] = []
    i = 0
    while i < len(tokens):
        if (
            tokens[i] in ("struct", "union")
            and i + 2 < len(tokens)
            and _IDENT.match(tokens[i + 1])
            and tokens[i + 2] == ";"
            and (not out or out[-1] in (";", "{", "}"))
        ):
            i += 3
            continue
        out.append(tokens[i])
        i += 1
    return out


def _drop_elaborated_keywords(tokens: list[str]) -> list[str]:
    out: list[str] = []
    for i, t in enumerate(tokens):
        if (
            t in ("struct", "union", "enum")
            and i + 2 < len(tokens)
            and _IDENT.match(tokens[i + 1])
            and tokens[i + 2] != "{"
            and (not out or out[-1] != "typedef")
        ):
            continue
        out.append(t)
    return out


def _drop_redundant_tags(tokens: list[str]) -> list[str]:
    """Drops the tag of `typedef struct X {...} X;`, equivalent to `typedef struct {...} X;`."""
    out = list(tokens)
    i = 0
    while i < len(out) - 2:
        if out[i] == "typedef" and out[i + 1] in ("struct", "union", "enum"):
            try:
                lbrace = out.index("{", i)
            except ValueError:
                break
            depth = 0
            for j in range(lbrace, len(out)):
                depth += out[j] == "{"
                depth -= out[j] == "}"
                if depth == 0:
                    break
            if (
                j + 2 < len(out)
                and out[j + 2] == ";"
                and out[lbrace - 1] == out[j + 1]
                and lbrace - 1 > i + 1
            ):
                del out[lbrace - 1]
        i += 1
    return out


def _sort_specifiers(tokens: list[str]) -> list[str]:
    out: list[str] = []
    stmt_start = 0  # index in `out` where the current declaration started
    i = 0
    n = len(tokens)
    while i < n:
        t = tokens[i]
        if t == "template" and i + 1 < n and tokens[i + 1] == "<":
            # A template header is not part of the decl-specifier sequence.
            depth = 0
            while True:
                out.append(tokens[i])
                depth += tokens[i] == "<"
                depth -= tokens[i] == ">"
                i += 1
                if depth == 0:
                    break
            stmt_start = len(out)
            continue
        if t in ("__attribute__", "__declspec") and i + 1 < n and tokens[i + 1] == "(":
            depth = 0
            while True:
                out.append(tokens[i])
                depth += tokens[i] == "("
                depth -= tokens[i] == ")"
                i += 1
                if depth == 0 and tokens[i - 1] == ")":
                    break
            continue
        if t in (";", "{", "}") or t.startswith("#"):
            out.append(t)
            stmt_start = len(out)
            i += 1
            continue
        if (
            t == "("
            and out
            and re.match(r"[A-Za-z_]\w*$", out[-1])
            and out[-1]
            not in (
                "__attribute__",
                "__declspec",
                "decltype",
                "sizeof",
            )
        ):
            # out[stmt_start:-1] is the decl-specifier sequence of a declarator.
            name = out.pop()
            prefix = out[stmt_start:]
            del out[stmt_start:]
            out += _canonical_prefix(prefix) + [name]
            stmt_start = len(out) + n  # only the first declarator per statement
        out.append(t)
        i += 1
    return out


def _canonical_prefix(prefix: list[str]) -> list[str]:
    specs: list[str] = []
    rest: list[str] = []
    i = 0
    while i < len(prefix):
        t = prefix[i]
        if t == "__attribute__" and i + 1 < len(prefix) and prefix[i + 1] == "(":
            depth = 0
            j = i + 1
            while True:
                depth += prefix[j] == "("
                depth -= prefix[j] == ")"
                if depth == 0:
                    break
                j += 1
            specs.append(" ".join(prefix[i : j + 1]))
            i = j + 1
            continue
        if t in SPECIFIERS:
            specs.append(t)
        else:
            rest.append(t)
        i += 1
    return sorted(specs) + rest


# ----------------------------------------------------------------------------
# Checks
# ----------------------------------------------------------------------------


class Env:
    def __init__(
        self, references: list[Path], generated: list[Path], clang: str | None
    ):
        self.tmp = Path(tempfile.mkdtemp(prefix="hipapigen-verify-"))
        self.clang = clang
        common = self.tmp / "common" / "hip"
        common.mkdir(parents=True)
        (common / "hip_version.h").write_text(HIP_VERSION_STUB)
        self.dirs = {}
        for tag in ("reference", "generated"):
            self.dirs[tag] = self.tmp / tag
            (self.dirs[tag] / "hip").mkdir(parents=True)
        for tag, files in (("reference", references), ("generated", generated)):
            for src in files:
                dst = self.dirs[tag] / include_rel(src)
                dst.parent.mkdir(parents=True, exist_ok=True)
                shutil.copy(src, dst)
        nv = PROJECTS_DIR / "hipother" / "hipnv" / "include"
        self.extra_includes = [nv] if nv.exists() else []

    def include_flags(self, tag: str) -> list[str]:
        dirs = (
            [self.dirs[tag], self.tmp / "common"]
            + SOURCE_INCLUDES
            + self.extra_includes
        )
        return [f"-I{d}" for d in dirs]

    def compiler(self, lang: str) -> list[str] | None:
        cmd = list(LANGS[lang])
        if cmd[0] == "{clang}":
            if self.clang is None:
                return None
            cmd[0] = self.clang
        return cmd

    def run(self, cmd: list[str], source: str) -> subprocess.CompletedProcess:
        return subprocess.run(cmd + ["-"], input=source, capture_output=True, text=True)

    def preprocess(
        self, tag: str, lang: str, defines: list[str], header: str = str(HEADER_REL)
    ) -> tuple[str, str]:
        cmd = self.compiler(lang) + ["-E", "-P", "-dD", "-D__HIP_PLATFORM_AMD__"]
        cmd += defines + self.include_flags(tag)
        res = self.run(cmd, f"#include <{header}>\n")
        return res.stdout, res.stderr if res.returncode else ""


def check_preprocessed(env: Env, headers: list[str]) -> bool:
    # Preprocess all configurations up front, in parallel.
    jobs = [
        (tag, lang, tuple(defines), header)
        for header in headers
        for lang in LANGS
        if env.compiler(lang) is not None
        for defines in DEFINE_SETS
        for tag in ("reference", "generated")
    ]
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count()) as pool:
        results = pool.map(lambda j: env.preprocess(j[0], j[1], list(j[2]), j[3]), jobs)
        env.cache = dict(zip(jobs, results))
    ok = True
    for header in headers:
        print(f" {header}:")
        ok &= _check_header(env, header)
    return ok


def _check_header(env: Env, header: str) -> bool:
    ok = True
    for lang in LANGS:
        if env.compiler(lang) is None:
            print(f"  skip {lang}: compiler not found")
            continue
        for defines in DEFINE_SETS:
            label = f"{lang} {' '.join(defines) or '(defaults)'}"
            key = (lang, tuple(defines), header)
            ref_out, ref_err = env.cache[("reference", *key)]
            gen_out, gen_err = env.cache[("generated", *key)]
            if ref_err or gen_err:
                # Configurations rejected by the reference must be rejected identically.
                same = bool(ref_err) == bool(gen_err)
                print(
                    f"  {'ok  ' if same else 'FAIL'} {label}: preprocessing error "
                    f"(reference={bool(ref_err)}, generated={bool(gen_err)})"
                )
                ok &= same
                continue
            ref_code, ref_macros = _split_pp_output(ref_out)
            gen_code, gen_macros = _split_pp_output(gen_out)
            ref, gen = normalize(ref_code), normalize(gen_code)
            if ref != gen:
                ok = False
                print(f"  FAIL {label}: token streams differ")
                _show_token_diff(ref, gen)
                continue
            ref_c, gen_c = c_linkage(ref_code), c_linkage(gen_code)
            if ref_c != gen_c:
                ok = False
                print(
                    f"  FAIL {label}: C linkage differs: only in reference "
                    f"{sorted(ref_c - gen_c)}, only generated {sorted(gen_c - ref_c)}"
                )
                continue
            if ref_macros != gen_macros:
                ok = False
                diff = {
                    m: (ref_macros.get(m), gen_macros.get(m))
                    for m in ref_macros.keys() | gen_macros.keys()
                    if ref_macros.get(m) != gen_macros.get(m)
                }
                print(f"  FAIL {label}: macro definitions differ: {diff}")
                continue
            print(f"  ok   {label}: {len(ref)} tokens, {len(ref_macros)} macros")
    return ok


def _split_pp_output(text: str) -> tuple[list[str], dict[str, str]]:
    """Splits `-E -dD` output into code tokens and the final macro table.

    Where a macro is defined does not matter as long as the code tokens (which
    show every expansion) and the macros left defined after the header are
    the same.
    """
    tokens: list[str] = []
    macros: dict[str, str] = {}
    for line in text.split("\n"):
        s = line.strip()
        m = re.match(r"#\s*(define|undef)\s+(\w+)(.*)", s)
        if m:
            directive, name, rest = m.groups()
            if re.fullmatch(r"HIP_INCLUDE_\w+_H", name):
                continue  # include guards (the headers are split differently)
            if directive == "define":
                macros[name] = " ".join(ctok.code_tokens(rest))
            else:
                macros.pop(name, None)
        elif s.startswith("#"):
            continue
        elif s:
            tokens += ctok.code_tokens(line)
    return tokens, macros


def _show_token_diff(ref: list[str], gen: list[str]) -> None:
    import difflib

    # Diff only what lies between the common prefix and suffix: the streams
    # are long, and SequenceMatcher is quadratic.
    start = 0
    while start < min(len(ref), len(gen)) and ref[start] == gen[start]:
        start += 1
    end = 0
    while end < min(len(ref), len(gen)) - start and ref[-1 - end] == gen[-1 - end]:
        end += 1
    context = ref[max(0, start - 12) : start]
    ref = context + ref[start : len(ref) - end]
    gen = context + gen[start : len(gen) - end]
    sm = difflib.SequenceMatcher(a=ref, b=gen, autojunk=False)
    shown = 0
    for op, a0, a1, b0, b1 in sm.get_opcodes():
        if op == "equal":
            continue
        ctx = " ".join(ref[max(0, a0 - 12) : a0])
        print(f"       ...{ctx}")
        print(f"       - {' '.join(ref[a0:a1])[:400]}")
        print(f"       + {' '.join(gen[b0:b1])[:400]}")
        shown += 1
        if shown >= 8:
            print("       (more differences omitted)")
            break


_BANNER_RE = re.compile(
    r"// WARNING: This file is generated.*?hipapigen\.py\.", re.DOTALL
)


def comment_words(text: str) -> collections.Counter:
    """Words of all doxygen comments (`/**`, `/*!`, `///`).

    Plain comments are developer notes; the spec keeps them as YAML comments
    and they are not generated, so they are not compared.
    """
    text = _BANNER_RE.sub("", text)
    # File docs differ with the split into several headers.
    text = re.sub(r"/\*\*(?:(?!\*/).)*?@file.*?\*/", "", text, flags=re.DOTALL)
    # `@return` and `@returns` are synonyms; the generator emits `@returns`.
    text = re.sub(r"([@\\])return\b", r"\1returns", text)
    words: collections.Counter = collections.Counter()
    for tok in ctok.tokenize(text):
        if tok.kind == "comment" and re.match(r"/\*[*!]|///", tok.text):
            words.update(re.findall(r"[A-Za-z0-9_]+", tok.text))
    return words


def check_docs(references: list[Path], generated: list[Path]) -> bool:
    ref = sum((comment_words(r.read_text()) for r in references), collections.Counter())
    gen = sum((comment_words(g.read_text()) for g in generated), collections.Counter())
    missing = ref - gen
    added = gen - ref
    if not missing and not added:
        print(f"  ok   all {sum(ref.values())} comment words preserved")
        return True
    print(
        f"  FAIL comment words differ: missing={dict(missing.most_common(20))} "
        f"added={dict(added.most_common(20))}"
    )
    return False


COMPILE_TESTS = {
    "c11": "#include <hip/hip_runtime_api.h>\nint main(void) { return hipSuccess; }\n",
    "c++17": "#include <hip/hip_runtime.h>\nint main() { return hipSuccess; }\n",
    "hip": """\
#include <hip/hip_runtime.h>
__global__ void k(float* p) { p[threadIdx.x] = 1.0f; }
int main() {
  float* p = nullptr;
  (void)hipMalloc(&p, 64);
  int grid = 0, block = 0;
  (void)hipOccupancyMaxPotentialBlockSize(&grid, &block, k);
  hipLaunchKernelGGL(k, dim3(1), dim3(16), 0, 0, p);
  (void)hipEventRecord(nullptr);
  return 0;
}
""",
}


def check_compile(env: Env) -> bool:
    """Compiles small programs against both headers.

    Passes if the generated header compiles cleanly, or, when the surrounding
    source-tree headers do not compile with the available toolchain (e.g. clr
    headers requiring a newer clang), if it produces exactly the same
    diagnostics as the reference header.
    """
    ok = True
    for lang, source in COMPILE_TESTS.items():
        base = env.compiler(lang)
        if base is None:
            print(f"  skip {lang}: compiler not found")
            continue
        cmd = base + ["-fsyntax-only", "-D__HIP_PLATFORM_AMD__", "-Wall", "-Werror"]
        if lang == "c11":
            cmd += ["-Wstrict-prototypes"]
        results = {}
        for tag in ("reference", "generated"):
            res = env.run(cmd + env.include_flags(tag), source)
            diag = res.stderr.replace(str(env.dirs[tag]), "<hip>")
            # Line numbers of the hand-written headers differ.
            diag = re.sub(r":\d+(:\d+)?:", ":", diag)
            diag = re.sub(r"(?m)^\s*\d+ \|", " |", diag)
            results[tag] = (res.returncode, diag)
        gen_rc, gen_diag = results["generated"]
        if gen_rc == 0:
            print(f"  ok   {lang} compiles")
        elif results["reference"] == results["generated"]:
            n = gen_diag.count("error:")
            print(f"  ok   {lang}: same {n} error(s) as reference (from other headers)")
        else:
            ok = False
            print(f"  FAIL {lang} compile:\n{gen_diag[:3000]}")
    return ok


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(
        description=__doc__.splitlines()[0],
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="\n".join(__doc__.splitlines()[2:]),
    )
    parser.add_argument(
        "--reference",
        type=Path,
        nargs="+",
        required=True,
        help="Reference (former hand-written) headers",
    )
    parser.add_argument(
        "--generated",
        type=Path,
        nargs="+",
        required=True,
        help="The hand-written headers that include generated headers, and the headers "
        "generated from the spec",
    )
    parser.add_argument(
        "--headers",
        nargs="+",
        default=[str(HEADER_REL)],
        help="Headers to preprocess and compare, each on its own (paths below include/)",
    )
    parser.add_argument("--clang", default=find_clang(), help="clang used for HIP mode")
    parser.add_argument(
        "--keep", action="store_true", help="Keep the temporary directory"
    )
    args = parser.parse_args(argv)

    env = Env(args.reference, args.generated, args.clang)
    try:
        print("Preprocessed token streams:")
        ok = check_preprocessed(env, args.headers)
        print("Documentation:")
        ok &= check_docs(args.reference, args.generated)
        print("Compilation of generated header:")
        ok &= check_compile(env)
    finally:
        if args.keep:
            print(f"Temporary files kept in {env.tmp}")
        else:
            shutil.rmtree(env.tmp)
    print("PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
