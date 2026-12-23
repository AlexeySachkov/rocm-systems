#!/usr/bin/env python3
# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Verifies that the generated HIP headers are equivalent to a reference header.

The generated side is runtimes/api-headers/include/hip: hip_runtime_api.h
(hand-written, it includes the generated headers) plus the headers generated
from the spec; the reference is a single, complete hip_runtime_api.h.

Checks performed:
  1. Preprocessed code token streams are identical (after a few
     semantics-preserving normalizations, listed in `normalize`) and the same
     macros (except include guards) are left defined, for a matrix of languages (C, C++11, C++17, HIP)
     and configuration macros (HIP_TARGET_API_VERSION, HIP_ABI_IMPL,
     __HIP_DISABLE_CPP_FUNCTIONS__, ...).
  2. Documentation is preserved: the multiset of words in doxygen comments
     matches (plain `//` comments are developer notes and are not generated).
  3. The generated header compiles (C, C++ and HIP host compilation) when
     included through hip/hip_runtime.h.

No ROCm build is needed: headers are used straight from the source tree and a
stub hip_version.h is synthesized.

Example (from the repository root):
    python3 projects/hip/tools/hipapigen/verify_header.py \\
        --reference /tmp/orig_hip_runtime_api.h \\
        --generated runtimes/api-headers/include/hip/hip_runtime_api*.h
"""

import argparse
import collections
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
    return _sort_specifiers(_drop_redundant_tags(out))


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
    def __init__(self, reference: Path, generated: list[Path], clang: str | None):
        self.tmp = Path(tempfile.mkdtemp(prefix="hipapigen-verify-"))
        self.clang = clang
        common = self.tmp / "common" / "hip"
        common.mkdir(parents=True)
        (common / "hip_version.h").write_text(HIP_VERSION_STUB)
        self.dirs = {}
        for tag in ("reference", "generated"):
            self.dirs[tag] = self.tmp / tag
            (self.dirs[tag] / "hip").mkdir(parents=True)
        shutil.copy(reference, self.dirs["reference"] / HEADER_REL)
        for src in generated:
            shutil.copy(src, self.dirs["generated"] / "hip" / src.name)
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

    def preprocess(self, tag: str, lang: str, defines: list[str]) -> tuple[str, str]:
        cmd = self.compiler(lang) + ["-E", "-P", "-dD", "-D__HIP_PLATFORM_AMD__"]
        cmd += defines + self.include_flags(tag)
        res = self.run(cmd, "#include <hip/hip_runtime_api.h>\n")
        return res.stdout, res.stderr if res.returncode else ""


def check_preprocessed(env: Env) -> bool:
    ok = True
    for lang in LANGS:
        if env.compiler(lang) is None:
            print(f"  skip {lang}: compiler not found")
            continue
        for defines in DEFINE_SETS:
            label = f"{lang} {' '.join(defines) or '(defaults)'}"
            ref_out, ref_err = env.preprocess("reference", lang, defines)
            gen_out, gen_err = env.preprocess("generated", lang, defines)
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


def check_docs(reference: Path, generated: list[Path]) -> bool:
    ref = comment_words(reference.read_text())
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
        "--reference", type=Path, required=True, help="Reference (hand-written) header"
    )
    parser.add_argument(
        "--generated",
        type=Path,
        nargs="+",
        required=True,
        help="hip_runtime_api.h and the headers generated from the spec",
    )
    parser.add_argument("--clang", default=find_clang(), help="clang used for HIP mode")
    parser.add_argument(
        "--keep", action="store_true", help="Keep the temporary directory"
    )
    args = parser.parse_args(argv)

    env = Env(args.reference, args.generated, args.clang)
    try:
        print("Preprocessed token streams:")
        ok = check_preprocessed(env)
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
