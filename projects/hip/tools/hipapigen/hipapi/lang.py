# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""C/C++ language plumbing for generated headers.

The spec describes the API only. Making the header usable from both C and C++
is the generator's job:

- C functions get C linkage: every stretch of declarations that contains C
  functions is wrapped in `extern "C" { ... }` (under `#ifdef __cplusplus`).
- C++ wrappers (templates, overloads) are not part of the spec: they are
  written by hand (hip_runtime_api_cxx.h).

Stretches are computed per conditional branch. Doxygen groups do not count as
boundaries: they are only comments in the output.
"""

from dataclasses import dataclass, field

from .spec import item_kind

NEUTRAL, C = "neutral", "c"
COND_KINDS = ("if", "ifdef", "ifndef")


def branches(item: dict) -> list[list]:
    out = [item["then"]] + [b["then"] for b in item.get("elifs", [])]
    if "else" in item:
        out.append(item["else"])
    return out


def flatten(items: list):
    """Yields items, descending into doxygen groups (which are transparent)."""
    for it in items:
        if "group" in it or "section" in it:
            yield from flatten(it["items"])
        else:
            yield it


def language(item: dict) -> str:
    """C for functions and conditionals with functions, else NEUTRAL."""
    kind = item_kind(item)
    if kind == "function":
        return C
    if kind in COND_KINDS:
        if any(language(x) == C for b in branches(item) for x in flatten(b)):
            return C
    return NEUTRAL


@dataclass
class Plan:
    """Lines to emit around items (keyed by id)."""

    before: dict[int, list[str]] = field(default_factory=dict)
    after: dict[int, list[str]] = field(default_factory=dict)
    # Support macros (e.g. __dparm, HIP_DEPRECATED) emitted once, before the
    # first extern "C" stretch whose functions use them: (text, uses(function)).
    prologue: list[tuple] = field(default_factory=list)
    # Texts emitted at most once, even if their item appears twice (YAML aliases).
    once: set[str] = field(default_factory=set)


EXTERN_C_OPEN = '#ifdef __cplusplus\nextern "C" {\n#endif'
EXTERN_C_CLOSE = "#ifdef __cplusplus\n}\n#endif"
# Default arguments of C-linkage functions exist only in C++.
DPARM = """\
#ifdef __cplusplus
#define __dparm(x) = x
#else
#define __dparm(x)
#endif"""


def plan(items: list, result: Plan | None = None) -> Plan:
    """Wraps the items in `extern "C"` if they declare C functions."""
    result = result or Plan()
    seq = list(flatten(items))
    if any(language(it) == C for it in seq):
        functions = [it for it, _ in _walk(seq) if item_kind(it) == "function"]
        for entry in list(result.prologue):
            text, uses = entry
            if any(uses(fn) for fn in functions):
                _add(result.before, seq[0], text)
                result.once.add(text)
                result.prologue.remove(entry)
        _add(result.before, seq[0], EXTERN_C_OPEN)
        _add(result.after, seq[-1], EXTERN_C_CLOSE)
    return result


def _walk(items: list):
    for it in items:
        yield it, None
        if item_kind(it) in COND_KINDS:
            for b in branches(it):
                yield from _walk(list(flatten(b)))


def _add(table: dict[int, list[str]], item: dict, text: str) -> None:
    table.setdefault(id(item), []).append(text)
