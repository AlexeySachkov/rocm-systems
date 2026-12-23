# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Generates C/C++ headers from a HIP API spec.

Output follows the clang-format style of the HIP headers (Google based,
100 columns), so generated headers read like hand-written ones.
"""

import re

from . import docs, lang
from .spec import fields_of, item_kind, params_of, type_name

COLUMNS = 100
# Trailing `///<` docs are aligned within an enum/struct only while the code
# part stays narrower than this; wider members get their own alignment.
MAX_ALIGN = 56

LICENSE = """\
/*
 * Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
 *
 * SPDX-License-Identifier: MIT
 */"""

GENERATED_BANNER = """\
// WARNING: This file is generated from the HIP API spec ({spec}).
// Do not edit it by hand: edit the spec and run projects/hip/tools/hipapigen/hipapigen.py."""

# Deprecated functions get HIP_DEPRECATED(...). The macros are also used by
# other HIP headers. HIP_ABI_IMPL (building the runtime) disables them.
DEPRECATED_MACROS = """\
#if defined(HIP_ABI_IMPL)
#define HIP_DEPRECATED(x)
#elif defined(_MSC_VER)
#define HIP_DEPRECATED(msg) __declspec(deprecated(msg))
#else
#define HIP_DEPRECATED(msg) __attribute__((deprecated(msg)))
#endif
#define HIP_DEPRECATED_MSG                                                                         \\
  "This API is marked as deprecated and might not be supported in future releases. For more "      \\
  "details please refer "                                                                          \\
  "https://github.com/ROCm/HIP/blob/develop/docs/reference/deprecated_api_list.md\""""

NODISCARD_OPEN = """\
#if __cplusplus >= 201703L
#define __HIP_NODISCARD [[nodiscard]]
#else
#define __HIP_NODISCARD
#endif"""

SIMPLE_KINDS = {"define", "typedef", "undef"}

# File docs of the generated headers.
API_DOC = "Declarations of the HIP runtime API."
SHARED_DOC = "Declarations of the HIP runtime API that are shared by all platforms."
REST_DOC = "Declarations of the HIP runtime API that the HIP runtime implements."


class HeaderEmitter:
    """Emits headers from a spec's items.

    Headers emitted by one emitter are included in that order, so state
    carries over from one to the next: doxygen groups opened by an earlier
    header are continued, and macros it defines (HIP_DEPRECATED, __dparm)
    are not defined again.
    """

    def __init__(self, spec: dict, spec_name: str):
        self.spec_name = spec_name
        self.out: list[str] = []
        self.seen_groups: set[str] = set()
        self.plan = lang.Plan()
        self.plan.prologue = [
            (lang.DPARM, lambda fn: any("default" in p for p in params_of(fn))),
            (DEPRECATED_MACROS, lambda fn: bool(fn.get("deprecated"))),
        ]
        self.emitted_once: set[str] = set()

    def emit(self, name: str, doc: str, items: list) -> str:
        """Emits header `name` (a file name, e.g. "hip_runtime_api_types.h")."""
        self.out = []
        self.lines(LICENSE)
        self.blank()
        self.doc_block(f"@file {name}\n\n@brief {doc}")
        self.blank()
        self.out.append(GENERATED_BANNER.format(spec=self.spec_name))
        self.blank()
        guard = include_guard(name)
        self.out += [f"#ifndef {guard}", f"#define {guard}"]
        self.blank()
        lang.plan(items, self.plan)
        self.items(items)
        self.blank()
        self.out.append("#endif")
        return "\n".join(self.out).rstrip() + "\n"

    # -- helpers -----------------------------------------------------------

    def blank(self) -> None:
        if self.out and self.out[-1] != "":
            self.out.append("")

    def lines(self, text: str) -> None:
        self.out += text.split("\n")

    def items(self, items: list) -> None:
        prev_kind = None
        i = 0
        while i < len(items):
            item = items[i]
            kind = item_kind(item)
            before = self.plan.before.get(id(item))
            if prev_kind is not None and (
                before
                or not (
                    kind in SIMPLE_KINDS
                    and prev_kind in SIMPLE_KINDS
                    and "doc" not in item
                    and "doxygen" not in item
                )
            ):
                self.blank()
            for text in before or []:
                if text in self.plan.once:
                    if text in self.emitted_once:
                        continue
                    self.emitted_once.add(text)
                self.lines(text)
            getattr(self, "emit_" + kind)(item)
            for text in self.plan.after.get(id(item), []):
                self.lines(text)
            prev_kind = kind
            i += 1

    def doc_block(self, text: str | None) -> None:
        if text:
            self.lines(docs.text_to_block_comment(text))

    # -- preprocessor --------------------------------------------------------

    def emit_undef(self, item: dict) -> None:
        self.out.append(f"#undef {item['undef']}")

    def emit_define(self, item: dict) -> None:
        head = f"#define {item['define']}"
        if "params" in item:
            head += "(" + ", ".join(item["params"]) + ")"
        value = item.get("value")
        doc = member_doc(item)
        if doc != item.get("doc"):
            item = {**item, "doc": doc}
        if value is not None and "\n" in value:
            self.doc_block(docs.render_doxygen(item))
            vlines = value.split("\n")
            rows = [head] + ["  " + v for v in vlines]
            for i, row in enumerate(rows[:-1]):
                self.out.append(row.ljust(COLUMNS - 1) + "\\")
            self.out.append(rows[-1])
            return
        line = head + (f" {value}" if value is not None else "")
        # A short brief-only doc stays on the macro's line.
        if doc and "doxygen" not in item and len(line) + 7 + len(doc) <= COLUMNS:
            self.out.append(f"{line}  ///< {doc}")
            return
        self.doc_block(docs.render_doxygen(item))
        self.out.append(line)

    def _conditional(self, item: dict, kind: str) -> None:
        self.out.append(f"#{kind} {item[kind]}")
        self.items(item["then"])
        for br in item.get("elifs", []):
            self.out.append(f"#elif {br['elif']}")
            self.items(br["then"])
        if "else" in item:
            self.out.append("#else")
            self.items(item["else"])
        self.out.append("#endif")

    def emit_if(self, item: dict) -> None:
        self._conditional(item, "if")

    def emit_ifdef(self, item: dict) -> None:
        self._conditional(item, "ifdef")

    def emit_ifndef(self, item: dict) -> None:
        self._conditional(item, "ifndef")

    # -- structure ----------------------------------------------------------

    def emit_group(self, item: dict) -> None:
        # A group without a title continues one defined elsewhere (possibly in
        # a header generated from another spec).
        continued = item["group"] in self.seen_groups or "title" not in item
        self.seen_groups.add(item["group"])
        self.lines(docs.render_group_open(item, continued))
        self.items(item["items"])
        self.blank()
        self.lines(docs.render_group_close())

    def emit_section(self, item: dict) -> None:
        self.items(item["items"])

    # -- declarations ---------------------------------------------------------

    def emit_typedef(self, item: dict) -> None:
        self.doc_block(docs.render_doxygen(item))
        decl = declarator(item["type"], item["typedef"])
        self.out.append(f"typedef {decl};")

    def emit_enum(self, item: dict) -> None:
        self._aggregate(item, "enum")

    def emit_struct(self, item: dict) -> None:
        self._aggregate(item, "struct")

    def emit_union(self, item: dict) -> None:
        self._aggregate(item, "union")

    def _aggregate(self, item: dict, kind: str) -> None:
        """Emits `typedef struct Name {...} Name;` (C needs the typedef for `Name`).

        `public_name` is the typedef name when it differs: `typedef struct Name {...}
        PublicName;`. `c_typedef: false` emits `struct Name {...};`.
        """
        nodiscard = item.get("nodiscard", False)
        if nodiscard:
            # [[nodiscard]] on a type requires C++17.
            self.lines(NODISCARD_OPEN)
        self.doc_block(docs.render_doxygen(item))
        typedef = item.get("c_typedef", True)
        head = ("typedef " if typedef else "") + kind
        if nodiscard:
            head += " __HIP_NODISCARD"
        for a in item.get("attributes", []):
            head += " " + a
        head += " " + item[kind]
        if item.get("base"):
            head += " " + item["base"]
        self.out.append(head + " {")
        rows = []  # (code, doc)
        if kind == "enum":
            enumerators = item["enumerators"]
            last = list(enumerators)[-1] if enumerators else None
            for name, body in enumerators.items():
                body = body or {}
                code = name + (f" = {body['value']}" if "value" in body else "")
                if name != last:
                    code += ","
                rows.append((code, member_doc(body)))
        rows += field_rows(fields_of(item))
        self.out += aligned_lines(rows, "  ")
        if "constructor" in item:
            self.constructor(item[kind], item["constructor"])
        self.out.append("}" + (f" {type_name(item)}" if typedef else "") + ";")
        if nodiscard:
            self.out.append("#undef __HIP_NODISCARD")
        if "size" in item:
            # The size is ABI.
            name = type_name(item)
            self.out += [
                "#ifdef __cplusplus",
                f'static_assert(sizeof({name}) == {item["size"]}, "{name} must be '
                f'{item["size"]} bytes");',
                "#endif",
            ]

    def constructor(self, name: str, ctor: dict) -> None:
        """A C++ constructor inside a C struct, visible to C++ only."""
        head = "  " + "".join(s + " " for s in ctor.get("specifiers", [])) + name + "("
        params = [param_text(p, cxx=True) for p in params_of(ctor)]
        tail = (
            f") : {ctor['initializers']} {{}}" if ctor.get("initializers") else ") {}"
        )
        self.out.append("#ifdef __cplusplus")
        one = wrap_call(head, params, tail)
        if len(one) == 1:
            self.out += one
        else:
            self.out += wrap_call(head, params, ")")
            self.out.append(f"      : {ctor['initializers']} {{}}")
        self.out.append("#endif")

    def emit_function(self, item: dict) -> None:
        suffix = " [Deprecated]" if item.get("deprecated") else ""
        self.doc_block(
            docs.render_doxygen(with_deprecation_warning(item), params_of(item), suffix)
        )
        prefix = ""
        if item.get("deprecated"):
            self.out.append(f"HIP_DEPRECATED({deprecation_message(item)})")
        for a in item.get("attributes", []):
            prefix += a + " "
        for s in item.get("specifiers", []):
            prefix += s + " "
        prefix += item.get("return_type", "hipError_t") + " "
        params = [param_text(p, cxx=False) for p in params_of(item)] or ["void"]
        suffix = " {" if "body" in item else ";"
        self.out += wrap_call(prefix + item["function"] + "(", params, ")" + suffix)
        if "body" in item:
            self.out += ["  " + l if l else "" for l in item["body"].split("\n")]
            self.out.append("}")


def field_rows(fields: list[dict], depth: int = 0) -> list[tuple[str, str | None]]:
    """(code, doc) rows for struct/union fields; nested aggregates span lines."""
    rows = []
    for f in fields:
        kind = next((k for k in ("struct", "union") if k in f), None)
        if kind:
            head = kind + (f" {f['type_name']}" if "type_name" in f else "") + " {"
            inner = aligned_lines(
                field_rows(f[kind], depth + 1), "  ", outer=2 * (depth + 1)
            )
            tail = "}" + (f" {f['name']}" if f["name"] else "") + ";"
            code = "\n".join([head, *inner, tail])
        else:
            code = declarator(f["type"], f["name"])
            code += (f" : {f['bits']}" if "bits" in f else "") + ";"
        rows.append((code, member_doc(f)))
    return rows


def aligned_lines(rows: list, indent: str, outer: int = 0) -> list[str]:
    """Aggregate members with `///<` docs aligned clang-format style.

    Consecutive documented members form an alignment run; an undocumented
    member ends the run. Docs are wrapped to the column limit, which is
    reduced by `outer` for members of nested aggregates.
    """
    columns = COLUMNS - outer
    out: list[str] = []
    runs: list[list] = []
    for row in rows:
        if not runs or row[1] is None or runs[-1][-1][1] is None:
            runs.append([])
        runs[-1].append(row)
    for run in runs:
        widths = [len(code.split("\n")[-1]) for code, _ in run]
        align = max(widths, default=0) + len(indent) + 2
        for code, doc in run:
            code_lines = code.split("\n")
            out += [indent + c if c else "" for c in code_lines[:-1]]
            last = indent + code_lines[-1]
            if doc is None:
                out.append(last)
                continue
            col = align
            if columns - col - 5 < 40 or col > MAX_ALIGN:
                col = len(last) + 2
            if columns - col - 5 < 30:
                # No room for a trailing doc: document the member from above.
                text = "\n".join(docs.wrap(doc, columns - len(indent) - 3))
                out += docs.text_to_block_comment(text, indent).split("\n")
                out.append(last)
                continue
            for i, d in enumerate(docs.wrap(doc, columns - col - 5)):
                prefix = last.ljust(col) if i == 0 else " " * col
                out.append((prefix + "///< " + d).rstrip())
    return out


def deprecation_message(item: dict) -> str:
    """Argument of HIP_DEPRECATED: the standard message or a custom one."""
    msg = item["deprecated"]
    if msg is True:
        return "HIP_DEPRECATED_MSG"
    return '"' + msg.replace("\\", "\\\\").replace('"', '\\"') + '"'


def with_deprecation_warning(item: dict) -> dict:
    """A deprecated function's doc warns about it: `@warning This API is
    deprecated.`, or `deprecated: <message>.` if `deprecated` has one.
    """
    deprecated = item.get("deprecated")
    if not deprecated:
        return item
    note = deprecation_note(deprecated)
    dox = dict(item.get("doxygen") or {})
    warnings = dox.get("warning", [])
    warnings = warnings if isinstance(warnings, list) else [warnings]
    dox["warning"] = ["This API is d" + note[1:]] + warnings
    return {**item, "doxygen": dox}


def deprecation_note(deprecated) -> str:
    """ "Deprecated." or "Deprecated: <message>." for a `deprecated` value."""
    if deprecated is True:
        return "Deprecated."
    return f"Deprecated: {deprecated}" + ("" if deprecated[-1] in ".!?" else ".")


def member_doc(member: dict) -> str | None:
    """Doc of an enumerator, field or macro; deprecation adds "Deprecated. <message>"."""
    doc = member.get("doc")
    deprecated = member.get("deprecated")
    if not deprecated:
        return doc
    note = deprecation_note(deprecated)
    return f"{doc} {note}" if doc else note


_ARRAY_RE = re.compile(r"^(.*?)\s*((?:\[[^\[\]]*\])+)$")


def declarator(type_: str, name: str | None) -> str:
    """Combines a type and a name, C style.

    Handles function pointer types `R (*)(A)` and array types `T[N]`, whose
    dimensions follow the name: `char[256]` and `name` give `char name[256]`.
    """
    name = name or ""
    if "(*)" in type_:
        return type_.replace("(*)", f"(*{name})", 1)
    array = ""
    m = _ARRAY_RE.match(type_)
    if m:
        type_, array = m.groups()
    out = f"{type_} {name}".rstrip() if name else type_
    return out + array


def param_text(p: dict, cxx: bool) -> str:
    text = declarator(p["type"], p.get("name"))
    if "default" in p:
        text += f" = {p['default']}" if cxx else f" __dparm({p['default']})"
    return text


def wrap_call(head: str, args: list[str], tail: str) -> list[str]:
    """Formats `head(arg, arg, ...)tail` within COLUMNS, clang-format style.

    Arguments are bin-packed and aligned after the open parenthesis; when that
    does not fit, the argument list starts on a new line indented by 4.
    """
    one = head + ", ".join(args) + tail
    if len(one) <= COLUMNS:
        return [one]
    for indent in (len(head), 4):
        lines = _pack(
            head if indent == len(head) else head.rstrip(), args, tail, indent
        )
        if lines is not None:
            return lines
    # Fall back to one argument per line even if too long.
    return [head + (",\n" + " " * len(head)).join(args) + tail]


def _pack(head: str, args: list[str], tail: str, indent: int) -> list[str] | None:
    pad = " " * indent
    lines: list[str] = []
    cur = head if indent > 4 else None
    if cur is None:
        lines.append(head)
        cur = pad
        start = True
    else:
        start = True
    for i, a in enumerate(args):
        piece = a + ("," if i < len(args) - 1 else tail)
        candidate = cur + ("" if start else " ") + piece
        limit = COLUMNS
        if len(candidate) <= limit:
            cur = candidate
            start = False
            continue
        if start:
            return None  # a single argument does not fit
        lines.append(cur)
        cur = pad + piece
        if len(cur) > COLUMNS:
            return None
        start = False
    lines.append(cur)
    return lines


def include_guard(name: str) -> str:
    """Include guard of a generated header, following the HIP convention."""
    return "HIP_INCLUDE_HIP_" + re.sub(r"\W", "_", name).upper()


def generate_header(spec: dict, spec_name: str, name: str) -> str:
    """The whole API in one header."""
    return HeaderEmitter(spec, spec_name).emit(name, API_DOC, spec["items"])


def generate_headers(
    spec: dict, spec_name: str, outputs: list[tuple[str, str, list]]
) -> list[str]:
    """Headers (name, doc, items), included in that order by the hand-written ones."""
    emitter = HeaderEmitter(spec, spec_name)
    return [emitter.emit(name, doc, items) for name, doc, items in outputs]


def generate_split_headers(
    spec: dict, spec_name: str, shared_name: str, rest_name: str
) -> tuple[str, str]:
    """The API in two headers: the declarations shared by all platforms, and the rest.

    Files of the spec marked `shared: true` go to the first header. The rest
    is the API that the HIP runtime implements; other platforms provide it in
    their own way. Some hand-written HIP headers need shared types (e.g.
    driver_types.h uses hipMemoryType) while the rest of the API needs theirs:
    they are included between the two.
    """
    shared = [f["item"] for f in spec["files"] if f["shared"]]
    rest = [f["item"] for f in spec["files"] if not f["shared"]]
    emitter = HeaderEmitter(spec, spec_name)
    return (
        emitter.emit(shared_name, SHARED_DOC, shared),
        emitter.emit(rest_name, REST_DOC, rest),
    )
