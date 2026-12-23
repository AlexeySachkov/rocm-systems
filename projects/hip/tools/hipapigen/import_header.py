#!/usr/bin/env python3
# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""One-time bootstrap: converts an existing hand-written HIP header to a YAML API spec.

This importer exists to migrate hip_runtime_api.h to the YAML spec without
hand-transcribing ~550 APIs. Once the spec is the source of truth, this script
is no longer part of the regular workflow (edit the YAML, then run
hipapigen.py).

The importer understands the subset of C/C++ used by the HIP headers. Anything
it cannot model structurally is preserved verbatim as a `code` item, so the
round trip is always lossless. Use verify_header.py to check equivalence.

Example:
    python3 import_header.py ../../include/hip/hip_runtime_api.h ../../api/hip_runtime_api
"""

import argparse
import re
import sys
import textwrap
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from hipapi import ctok, docs, spec  # noqa: E402

# ----------------------------------------------------------------------------
# Stage 1: split the header into segments (comments, directives, statements).
# ----------------------------------------------------------------------------


@dataclass
class Segment:
    kind: str  # comment, pp, code
    text: str
    line: int  # 1-based line number in the source header
    blank_before: bool = False  # separated from previous segment by a blank line
    newline_before: bool = True  # starts on a new line
    trailing: str | None = None  # same-line comment following a code statement


_IDENT_RE = re.compile(r"[A-Za-z_]\w*")


class SegmentLexer:
    def __init__(self, text: str):
        self.text = text
        self.pos = 0

    def line_of(self, pos: int) -> int:
        return self.text.count("\n", 0, pos) + 1

    def run(self) -> list[Segment]:
        segs: list[Segment] = []
        text = self.text
        newlines = 1  # newlines seen since the previous segment
        while self.pos < len(text):
            c = text[self.pos]
            if c == "\n":
                newlines += 1
                self.pos += 1
                continue
            if c in " \t\r":
                self.pos += 1
                continue
            start = self.pos
            blank = newlines >= 2
            newline_before = newlines >= 1
            newlines = 0
            if c == "#" and self._at_line_start(start):
                seg = Segment("pp", self._scan_pp(), self.line_of(start))
            elif text.startswith("/*", start) or text.startswith("//", start):
                seg = Segment("comment", self._scan_comment(), self.line_of(start))
                # Merge consecutive `//` lines into one comment segment.
                if (
                    segs
                    and seg.text.startswith("//")
                    and segs[-1].kind == "comment"
                    and segs[-1].text.startswith("//")
                    and newline_before
                    and not blank
                    and segs[-1].newline_before
                ):
                    segs[-1].text += "\n" + seg.text
                    continue
            else:
                seg = Segment("code", self._scan_code(), self.line_of(start))
                seg.trailing = self._scan_trailing_comment()
            seg.blank_before = blank
            seg.newline_before = newline_before
            segs.append(seg)
        return segs

    def _at_line_start(self, pos: int) -> bool:
        line_start = self.text.rfind("\n", 0, pos) + 1
        return self.text[line_start:pos].strip() == ""

    def _scan_pp(self) -> str:
        text = self.text
        out = []
        while True:
            end = text.find("\n", self.pos)
            if end < 0:
                end = len(text)
            line = text[self.pos : end]
            self.pos = end
            if line.endswith("\\"):
                out.append(line[:-1].rstrip())
                self.pos += 1
                continue
            out.append(line)
            break
        return "\n".join(out)

    def _scan_comment(self) -> str:
        text = self.text
        if text.startswith("//", self.pos):
            end = text.find("\n", self.pos)
            end = len(text) if end < 0 else end
        else:
            end = text.index("*/", self.pos) + 2
        out = text[self.pos : end]
        self.pos = end
        return out

    def _scan_trailing_comment(self) -> str | None:
        """Consumes a comment that follows a statement on the same line."""
        text = self.text
        p = self.pos
        while p < len(text) and text[p] in " \t":
            p += 1
        if text.startswith("//", p) or text.startswith("/*", p):
            self.pos = p
            comment = self._scan_comment()
            if "\n" in comment:
                raise ValueError("multi-line trailing comment not supported")
            return comment
        return None

    def _scan_code(self) -> str:
        """Scans one top-level statement.

        Ends at `;` at nesting depth 0, after the `}` closing a function or
        namespace body, or right after an `extern "C" {` opener.
        """
        text = self.text
        start = self.pos
        depth = 0
        first_brace_prefix: str | None = None
        while self.pos < len(text):
            c = text[self.pos]
            if text.startswith("//", self.pos) or text.startswith("/*", self.pos):
                self._scan_comment()
                continue
            if c == '"' or c == "'":
                self._scan_literal(c)
                continue
            if (
                c == "\n"
                and depth > 0
                and text[self.pos + 1 :].lstrip(" \t").startswith("#")
            ):
                # Directive inside a declaration (e.g. C++-only constructor in
                # dim3): keep it as part of the statement; it is imported verbatim.
                self.pos = text.index("\n", self.pos + 1)
                continue
            if c in "([{":
                if c == "{" and depth == 0:
                    first_brace_prefix = text[start : self.pos]
                    if re.fullmatch(r'\s*extern\s+"C"\s*', first_brace_prefix):
                        self.pos += 1
                        return text[start : self.pos]
                depth += 1
            elif c in ")]}":
                depth -= 1
                if depth < 0:
                    # Stray `}` closing an extern "C" block.
                    self.pos += 1
                    return text[start : self.pos]
                if c == "}" and depth == 0 and _is_body_definition(first_brace_prefix):
                    self.pos += 1
                    # Allow an optional `;` after a function body.
                    return text[start : self.pos]
            elif c == ";" and depth == 0:
                self.pos += 1
                return text[start : self.pos]
            self.pos += 1
        raise ValueError(f"unterminated statement at line {self.line_of(start)}")

    def _scan_literal(self, quote: str) -> None:
        text = self.text
        self.pos += 1
        while text[self.pos] != quote:
            if text[self.pos] == "\\":
                self.pos += 1
            self.pos += 1
        self.pos += 1


def _is_body_definition(prefix: str | None) -> bool:
    if prefix is None:
        return False
    p = ctok.code_tokens(prefix)
    if not p:
        return False
    if p[0] in ("typedef", "struct", "union", "enum", "class"):
        return False
    return p[0] == "namespace" or ")" in p


# ----------------------------------------------------------------------------
# Stage 2: build the conditional tree and convert statements to spec items.
# ----------------------------------------------------------------------------

_DIRECTIVE_RE = re.compile(r"#\s*(\w+)\s*(.*)", re.DOTALL)
_GROUP_OPEN_RE = re.compile(r"@defgroup\s+(\w+)[ \t]*([^\n]*)")


class HeaderImportError(Exception):
    pass


def is_doc_comment(text: str) -> bool:
    return (
        (text.startswith("/**") and not text.startswith("/**<") and text != "/**/")
        or text.startswith("/*!")
        or (text.startswith("///") and not text.startswith("///<"))
    )


def has_group_marker(text: str) -> bool:
    return bool(re.search(r"@(defgroup|addtogroup|\{|\}|file\b)", text))


@dataclass
class Frame:
    items: list
    cond_item: dict | None = None
    branch: str = "then"


class TreeBuilder:
    def __init__(self, segments: list[Segment]):
        self.segments = segments

    def build(self) -> dict:
        segs = self.segments
        # Detect the include guard.
        idx_guard = next(i for i, s in enumerate(segs) if s.kind == "pp")
        m1 = re.fullmatch(r"#ifndef\s+(\w+)", segs[idx_guard].text.strip())
        m2 = re.fullmatch(r"#define\s+(\w+)", segs[idx_guard + 1].text.strip())
        if not (m1 and m2 and m1.group(1) == m2.group(1)):
            raise HeaderImportError("include guard not found")
        self.guard = m1.group(1)
        prologue = self.convert(segs[:idx_guard])
        # Find the #endif matching the guard.
        depth = 0
        guard_end = None
        for i in range(idx_guard, len(segs)):
            s = segs[i]
            if s.kind != "pp":
                continue
            d = _DIRECTIVE_RE.match(s.text).group(1)
            if d in ("if", "ifdef", "ifndef"):
                depth += 1
            elif d == "endif":
                depth -= 1
                if depth == 0:
                    guard_end = i
                    break
        body = self.convert(segs[idx_guard + 2 : guard_end])
        epilogue = self.convert(segs[guard_end + 1 :])
        # The prologue is the license (emitted by the generator) and the
        # `@file` doc, which becomes the spec's top-level doc.
        file_doc = None
        for it in prologue:
            c = it.get("comment", "")
            if "@file" in c:
                text = docs.comment_to_text(c)
                text = re.sub(r"^\s*@file[^\n]*\n?", "", text, flags=re.M)
                file_doc = textwrap.dedent(text).strip()
        tree = {"guard": self.guard, "items": body, "epilogue": epilogue}
        if file_doc:
            tree.update(docs.split_doc(docs.parse_doxygen(file_doc)))
        return tree

    def convert(self, segs: list[Segment]) -> list:
        root = Frame(items=[])
        stack = [root]
        pending_doc: Segment | None = None

        def flush_doc():
            # A doc comment that documents no declaration is kept as a note.
            nonlocal pending_doc
            if pending_doc is not None:
                note = docs.comment_to_text(pending_doc.text)
                stack[-1].items.append({"note": note})
                pending_doc = None

        for seg in segs:
            if seg.kind == "comment":
                if is_doc_comment(seg.text) and not has_group_marker(seg.text):
                    flush_doc()
                    pending_doc = seg
                elif is_doc_comment(seg.text) or has_group_marker(seg.text):
                    flush_doc()
                    stack[-1].items.append(comment_item(seg))
                else:
                    # A plain comment is a developer note. It does not separate
                    # a doc comment from the declaration it documents.
                    note = plain_comment_note(seg.text)
                    if note:
                        stack[-1].items.append({"note": note})
                continue
            if seg.kind == "pp":
                m = _DIRECTIVE_RE.match(seg.text)
                directive, rest = m.group(1), m.group(2)
                # Plain comments on directives (`#endif  // __cplusplus`) only
                # restate the code; `///<` docs on defines are kept.
                rest, trailing = split_trailing_comment(rest)
                if directive in ("if", "ifdef", "ifndef"):
                    # A pending doc carries into the conditional: it documents
                    # the first declaration inside (e.g. versioned APIs).
                    cond = {directive: rest.strip(), "then": []}
                    stack[-1].items.append(cond)
                    stack.append(Frame(items=cond["then"], cond_item=cond))
                    continue
                if directive in ("elif", "else", "endif"):
                    flush_doc()
                    frame = stack[-1]
                    cond = frame.cond_item
                    if cond is None:
                        raise HeaderImportError(
                            f"unbalanced #{directive} at line {seg.line}"
                        )
                    stack.pop()
                    if directive == "elif":
                        branch = {"elif": rest.strip(), "then": []}
                        cond.setdefault("elifs", []).append(branch)
                        stack.append(Frame(items=branch["then"], cond_item=cond))
                    elif directive == "else":
                        cond["else"] = []
                        stack.append(Frame(items=cond["else"], cond_item=cond))
                    continue
                if directive == "define":
                    doc = None
                    if pending_doc is not None and not seg.blank_before:
                        doc = pending_doc
                        pending_doc = None
                    flush_doc()
                    stack[-1].items.append(define_item(rest, trailing, doc))
                    continue
                flush_doc()
                item = {}
                if directive == "include":
                    item["include"] = rest.strip()
                elif directive == "undef":
                    item["undef"] = rest.strip()
                elif directive == "error":
                    item["error"] = rest.strip()
                elif directive == "pragma":
                    item["pragma"] = rest.strip()
                else:
                    raise HeaderImportError(
                        f"unsupported directive #{directive} at line {seg.line}"
                    )
                stack[-1].items.append(item)
                continue
            # code
            doc = None
            if pending_doc is not None:
                doc = pending_doc
                pending_doc = None
            try:
                item = code_item(seg.text, doc)
            except Exception as e:  # noqa: BLE001
                raise HeaderImportError(f"line {seg.line}: {e}") from e
            stack[-1].items.append(item)
        flush_doc()
        if len(stack) != 1:
            raise HeaderImportError("unbalanced conditionals")
        return root.items


def split_trailing_comment(rest: str) -> tuple[str, str | None]:
    """Splits `X // comment` in a directive into (X, comment)."""
    toks = ctok.tokenize(rest)
    if toks and toks[-1].kind == "comment" and "\n" not in toks[-1].text:
        idx = rest.rfind(toks[-1].text)
        return rest[:idx].rstrip(), toks[-1].text
    return rest, None


def comment_item(seg: Segment) -> dict:
    return {"comment": seg.text}


_GROUP_END_NOTE_RE = re.compile(
    r"(?i)^(doxygen end|end doxygen|end of|doxygen end of)\b"
)


def plain_comment_note(comment: str) -> str | None:
    """Text of a plain `//` or `/* */` comment, or None if it carries nothing.

    Separator lines (`//---`) and "end of group" markers are dropped: groups are
    structured in the spec, so the generator emits their boundaries.
    """
    if comment.startswith("/*"):
        lines = comment[2:-2].split("\n")
    else:
        lines = [re.sub(r"^\s*//", "", l) for l in comment.split("\n")]
    lines = [l.strip() for l in lines]
    lines = [l for l in lines if l and not re.fullmatch(r"[-=*]+", l)]
    if not lines or _GROUP_END_NOTE_RE.match(lines[0]):
        return None
    return "\n".join(lines)


def define_item(rest: str, trailing: str | None, doc: Segment | None) -> dict:
    m = re.match(r"(\w+)(\([^)]*\))?[ \t]*(.*)", rest, re.DOTALL)
    name, params, value = m.group(1), m.group(2), m.group(3)
    item: dict = {"define": name}
    if params is not None:
        item["params"] = [p.strip() for p in params[1:-1].split(",") if p.strip()]
    value = "\n".join(line.strip() for line in value.split("\n")).strip()
    if value:
        item["value"] = value
    if doc is not None:
        item["doc"] = docs.comment_to_text(doc.text)
    if trailing:
        if trailing.startswith("///<"):
            item["doc"] = docs.unwrap(docs.comment_to_text(trailing))
    return item


# ----------------------------------------------------------------------------
# Stage 3: declaration parsing.
# ----------------------------------------------------------------------------

SPECIFIERS = ("static", "inline", "extern", "__host__", "__device__", "constexpr")
TYPE_KEYWORDS = {
    "void",
    "char",
    "short",
    "int",
    "long",
    "float",
    "double",
    "signed",
    "unsigned",
    "bool",
    "const",
    "volatile",
    "struct",
    "enum",
    "union",
}


# Text of the statement being parsed; token offsets index into it.
_stmt_text = ""


def src(toks: list) -> str:
    """Returns the source text spanned by `toks` with whitespace collapsed."""
    if not toks:
        return ""
    return ctok.collapse_ws(_stmt_text[toks[0].pos : toks[-1].end])


def code_item(text: str, doc: Segment | None) -> dict:
    global _stmt_text
    _stmt_text = text
    toks = ctok.tokenize(text)
    code = [t for t in toks if t.kind != "comment"]
    words = [t.text for t in code]
    doc_text = docs.comment_to_text(doc.text) if doc is not None else None

    def raw() -> dict:
        item: dict = {}
        if doc_text is not None:
            item["doc"] = doc_text
        item["code"] = dedent_code(text)
        return item

    if re.search(r"^\s*#", text, re.MULTILINE):
        return raw()
    if words[:1] == ["typedef"]:
        return typedef_item(toks, doc_text) or raw()
    if words[:1] in (["struct"], ["union"], ["enum"]) and "{" in words:
        return aggregate_item(toks, doc_text, typedef=False) or raw()
    if words[:1] in (["namespace"], ["extern"], ["}"]):
        return raw()
    fn = function_item(toks, doc_text)
    return fn if fn is not None else raw()


def dedent_code(text: str) -> str:
    """Top-level statements start at column 0; keep their lines as written."""
    return "\n".join(l.rstrip() for l in text.split("\n")).rstrip()


def split_top_level(toks: list, sep: str, angles: bool = False) -> list[list]:
    """Splits tokens at `sep` outside brackets (and `<...>` if `angles`).

    Parameter lists need `angles`: `texture<T, dim, readMode>& tex` is one
    parameter.
    """
    opening, closing = ("([{<", ")]}>") if angles else ("([{", ")]}")
    parts: list[list] = [[]]
    depth = 0
    for t in toks:
        if t.kind == "punct" and t.text in opening:
            depth += 1
        elif t.kind == "punct" and t.text in closing:
            depth -= 1
        if depth == 0 and t.kind == "punct" and t.text == sep:
            parts.append([])
            continue
        parts[-1].append(t)
    return parts


def find_matching(toks: list, idx: int) -> int:
    open_t = toks[idx].text
    close_t = {"(": ")", "[": "]", "{": "}"}[open_t]
    depth = 0
    for i in range(idx, len(toks)):
        if toks[i].text == open_t:
            depth += 1
        elif toks[i].text == close_t:
            depth -= 1
            if depth == 0:
                return i
    raise ValueError("unbalanced brackets")


def strip_comments(toks: list) -> list:
    return [t for t in toks if t.kind != "comment"]


def parse_attributes(code: list) -> tuple[dict, list]:
    """Pulls leading HIP_DEPRECATED(...) and __attribute__(...) out of a declaration."""
    attrs: dict = {}
    i = 0
    while i < len(code):
        t = code[i]
        if t.text == "HIP_DEPRECATED" and code[i + 1].text == "(":
            end = find_matching(code, i + 1)
            msg = src(code[i + 2 : end])
            # The standard message is the generator's default.
            attrs["deprecated"] = (
                True if msg == "HIP_DEPRECATED_MSG" else msg.strip('"')
            )
            i = end + 1
            continue
        if t.text == "__attribute__" and code[i + 1].text == "(":
            end = find_matching(code, i + 1)
            attrs.setdefault("attributes", []).append(src(code[i : end + 1]))
            i = end + 1
            continue
        break
    return attrs, code[i:]


def function_item(toks: list, doc_text: str | None) -> dict | None:
    code = strip_comments(toks)
    item: dict = {}
    template = None
    if code and code[0].text == "template":
        # template <...>
        depth = 0
        for j in range(1, len(code)):
            if code[j].text == "<":
                depth += 1
            elif code[j].text == ">":
                depth -= 1
                if depth == 0:
                    break
        template = src(code[2:j])
        code = code[j + 1 :]
    attrs, code = parse_attributes(code)
    # Find the declarator's parameter list: first top-level "(" preceded by an
    # identifier that is not an attribute-like macro.
    paren = None
    for i, t in enumerate(code):
        if t.text in ("{", ";", "="):
            break
        if t.text == "(" and i > 0 and code[i - 1].kind == "ident":
            paren = i
            break
    if paren is None or paren < 2:
        return None
    name = code[paren - 1].text
    prefix = code[: paren - 1]
    close = find_matching(code, paren)
    after = code[close + 1 :]
    specifiers = []
    rtype_toks = []
    for t in prefix:
        if t.text in SPECIFIERS:
            specifiers.append(t.text)
        else:
            rtype_toks.append(t)
    if not rtype_toks:
        return None
    # Everything between ")" and ";"/"{" are trailing attributes (none expected).
    body = None
    if after and after[-1].text == ";" and len(after) == 1:
        pass
    elif after and after[0].text == "{" and after[-1].text == "}":
        body = after
    else:
        return None
    params = parse_params(code[paren + 1 : close])
    if params is None:
        return None

    item["function"] = name
    if template is not None:
        item["template"] = template
    if specifiers:
        item["specifiers"] = specifiers
    item.update(attrs)
    rtype = ctok.join_tokens(rtype_toks)
    if rtype != "hipError_t":
        item["return_type"] = rtype
    item["params"] = params
    if doc_text is not None:
        sections = docs.parse_doxygen(doc_text)
        docs.attach_param_docs(sections, params)
        if rtype == "hipError_t" and "returns" in sections:
            _split_returns_note(sections)
            sections["returns"] = error_returns(sections["returns"])
        item.update(docs.split_doc(sections))
    if body is not None:
        item["body"] = body_text(body)
    return item


_ERROR_CODE = r"#?\b(hip(?:Success|Error\w+))\b"
_ERROR_ENTRY_RE = re.compile(
    _ERROR_CODE + r"(?:\s*\(([^()]*)\)|\s+(?:if|when)\s+(.*?)(?=,\s*#|\.?\s*$))?"
)
_ERROR_SEP_RE = re.compile(r"\s*(?:,|\bor\b|\band\b)?\s*")


def _split_returns_note(sections: dict) -> None:
    """`@returns <codes> Note: <text>` holds a note; make it a real `@note`."""
    returns = sections["returns"]
    if not isinstance(returns, str):
        return
    codes, sep, note = returns.partition(" Note: ")
    if not sep or _parse_error_list(codes) is None:
        return
    sections["returns"] = codes
    notes = sections.get("note", [])
    notes = notes if isinstance(notes, list) else [notes]
    sections["note"] = [note] + notes if notes else note


def error_returns(returns: str | list[str]) -> str | list:
    """Converts `@returns #hipSuccess, #hipErrorX (when ...)` texts to code lists.

    Each entry is a code name or `{code, when}`. Text that is not just a list
    of error codes (with optional parenthesized or `if ...` conditions) is
    returned unchanged.
    """
    texts = returns if isinstance(returns, list) else [returns]
    entries: list = []
    for text in texts:
        parsed = _parse_error_list(text)
        if parsed is None:
            return returns
        for e in parsed:
            code = e if isinstance(e, str) else e["code"]
            if all(code != (x if isinstance(x, str) else x["code"]) for x in entries):
                entries.append(e)
    return entries


def _parse_error_list(text: str) -> list | None:
    entries: list = []
    pos = 0
    text = text.strip().rstrip(".").strip()
    while pos < len(text):
        m = _ERROR_ENTRY_RE.match(text, pos)
        if not m:
            return None
        code, paren, clause = m.groups()
        when = (paren or clause or "").strip()
        when = re.sub(r"^(if|when)\s+", "", when)
        if re.search(r"#hip|\botherwise\b", when, re.IGNORECASE):
            return None  # prose about other codes: keep the text
        entries.append({"code": code, "when": when} if when else code)
        pos = m.end()
        sep = _ERROR_SEP_RE.match(text, pos)
        pos = sep.end()
        if pos < len(text) and sep.group().strip() == "" and m.end() == pos:
            return None  # no separator between entries
    return entries or None


def body_text(body: list) -> str:
    """Returns the function body (without braces) as dedented source lines."""
    inner = _stmt_text[body[0].end : body[-1].pos]
    lines = inner.split("\n")
    if lines and not lines[0].strip():
        lines = lines[1:]
    if lines and not lines[-1].strip():
        lines = lines[:-1]
    if len(lines) == 1 and "\n" not in inner:
        return lines[0].strip()
    indent = min((len(l) - len(l.lstrip()) for l in lines if l.strip()), default=0)
    return "\n".join(l[indent:].rstrip() for l in lines)


def parse_params(ptoks: list) -> list | None:
    if not ptoks:
        return []
    if [t.text for t in ptoks] == ["void"]:
        return []
    params = []
    for part in split_top_level(ptoks, ",", angles=True):
        p = parse_param(part)
        if p is None:
            return None
        params.append(p)
    return params


def parse_param(part: list) -> dict | None:
    if not part:
        return None
    default = None
    # __dparm(x) or = x
    for i, t in enumerate(part):
        if t.text == "__dparm" and i + 1 < len(part) and part[i + 1].text == "(":
            end = find_matching(part, i + 1)
            if end != len(part) - 1:
                return None
            default = src(part[i + 2 : end])
            part = part[:i]
            break
        if t.text == "=":
            default = src(part[i + 1 :])
            part = part[:i]
            break
    p = parse_declarator(part)
    if p is None:
        return None
    if default is not None:
        p["default"] = default
    return p


def parse_declarator(part: list) -> dict | None:
    """Parses `type name`, `type (*name)(args)`, `type name[N]` or unnamed `type`."""
    texts = [t.text for t in part]
    if not part:
        return None
    if texts == ["..."]:
        return {"name": None, "type": "..."}
    array = None
    if texts[-1] == "]":
        # The array size may contain parentheses: `pad[8 - sizeof(X)]`.
        depth = 0
        for j in range(len(texts) - 1, -1, -1):
            depth += texts[j] == "]"
            depth -= texts[j] == "["
            if depth == 0:
                break
        array = src(part[j:])
        part = part[:j]
        texts = texts[:j]
    # Function pointer: T (*name)(args)
    if "(" in texts and not array:
        i = texts.index("(")
        if (
            i + 2 < len(texts)
            and texts[i + 1] == "*"
            and part[i + 2].kind == "ident"
            and texts[i + 3] == ")"
        ):
            name = texts[i + 2]
            type_toks = part[: i + 2] + part[i + 3 :]
            return {"name": name, "type": ctok.join_tokens(type_toks)}
        return None
    last = part[-1]
    if (
        len(part) >= 2
        and last.kind == "ident"
        and last.text not in TYPE_KEYWORDS
        and texts[-2] not in ("struct", "enum", "union")
    ):
        p = {"name": last.text, "type": ctok.join_tokens(part[:-1])}
    else:
        p = {"name": None, "type": ctok.join_tokens(part)}
    if array:
        p["array"] = array
    return p


def typedef_item(toks: list, doc_text: str | None) -> dict | None:
    code = strip_comments(toks)
    words = [t.text for t in code]
    if len(words) >= 2 and words[1] in ("struct", "union", "enum") and "{" in words:
        return aggregate_item(toks, doc_text, typedef=True)
    # typedef <type> name;  /  typedef R (*name)(args);
    decl = parse_declarator(code[1:-1])
    if decl is None or decl["name"] is None:
        return None
    item: dict = {"typedef": decl["name"], "type": decl["type"]}
    if "array" in decl:
        item["array"] = decl["array"]
    if doc_text is not None:
        item["doc"] = doc_text
    return item


def aggregate_item(toks: list, doc_text: str | None, typedef: bool) -> dict | None:
    i = 1 if typedef else 0
    while toks[i].kind == "comment":
        i += 1
    kind = toks[i].text  # struct / union / enum
    # Locate body braces.
    lbrace = next(j for j in range(i, len(toks)) if toks[j].text == "{")
    rbrace = find_matching(toks, lbrace)
    head = strip_comments(toks[i + 1 : lbrace])
    tail = strip_comments(toks[rbrace + 1 :])
    item: dict = {kind: None}
    # head: [attrs...] [Tag] [base]
    pre_attrs = []
    tag = None
    base = None
    rest = list(head)
    while rest and rest[0].text in ("__HIP_NODISCARD",):
        pre_attrs.append(rest.pop(0).text)
    if rest and rest[0].kind == "ident":
        tag = rest.pop(0).text
    if rest:
        if kind == "enum" and len(rest) >= 1:
            base = ctok.join_tokens(rest)
        else:
            return None
    if typedef:
        tail_texts = [t.text for t in tail]
        if len(tail_texts) != 2 or tail_texts[1] != ";":
            return None
        alias = tail_texts[0]
    else:
        if [t.text for t in tail] != [";"]:
            return None
        alias = None
    # The kind key holds the name code uses: the typedef name when there is
    # one, otherwise the tag. The C tag is recorded only when it differs.
    if alias is None and tag is None:
        if kind != "enum":
            return None
        item = {"constants": None}  # anonymous enum: just named constants
    elif alias is None:
        item[kind] = tag
        item["c_typedef"] = False
    else:
        item[kind] = alias
        if tag is not None and tag != alias:
            item["tag"] = tag
    if pre_attrs:
        item["attributes"] = pre_attrs
    if base:
        item["base"] = base
    if doc_text is not None:
        item["doc"] = doc_text
    body = toks[lbrace + 1 : rbrace]
    if kind == "enum":
        members = parse_enum_body(body)
        key = "enumerators"
    else:
        members = parse_struct_body(body)
        key = "fields"
    if members is None:
        return None
    if "constants" in item:
        item["constants"] = members
    else:
        item[key] = members
    return item


def group_members(body: list, sep: str) -> tuple[list[dict], list[str]] | None:
    """Splits an aggregate body into members with attached comments.

    Returns (members, end_comments) where every member is a dict with keys
    `code` (tokens), `doc` (list of `///<` comment texts), `comments` (leading
    non-doc comments) and `trailing` (non-doc comment on the same line).
    """
    members: list[dict] = []
    pending_comments: list[str] = []
    pending_docs: list[str] = []
    cur: dict | None = None
    last_closed: dict | None = None
    last_line = -1
    depth = 0
    for t in body:
        if t.kind == "comment":
            if depth > 0:
                # Inside a nested aggregate: parsed with it (see nested_field).
                cur["code"].append(t)
                continue
            target = cur if cur is not None and cur["code"] else last_closed
            if is_doc_comment(t.text) and t.nl_before:
                # `/** ... */` or `///` on its own line documents the next member.
                pending_docs.append(t.text)
                continue
            if t.is_doc_trailing():
                if target is not None and (not t.nl_before or target.get("inline_doc")):
                    target["doc"].append(t.text)
                    target["inline_doc"] = True
                else:
                    # `///<` on its own line before any documented member: it
                    # documents the *next* member (misplaced doc marker).
                    pending_docs.append(t.text)
            elif (
                target is not None and not t.nl_before and t.line == target["end_line"]
            ):
                target["trailing"].append(t.text)
            else:
                pending_comments.append(t.text)
            continue
        if cur is None:
            cur = {
                "code": [],
                "doc": pending_docs,
                "comments": pending_comments,
                "trailing": [],
                "end_line": t.line,
            }
            pending_comments = []
            pending_docs = []
        if t.text in "([{":
            depth += 1
        elif t.text in ")]}":
            depth -= 1
        if depth == 0 and t.text == sep:
            cur["end_line"] = t.line
            members.append(cur)
            last_closed = cur
            cur = None
            continue
        cur["code"].append(t)
        cur["end_line"] = t.line
    if cur is not None and cur["code"]:
        members.append(cur)
    return members, pending_comments


def member_common(m: dict, out: dict) -> dict:
    notes = [plain_comment_note(c) for c in m["comments"] + m["trailing"]]
    notes = [n for n in notes if n]
    if notes:
        out["__notes__"] = notes
    if m["doc"]:
        out["doc"] = docs.unwrap("\n".join(docs.comment_to_text(d) for d in m["doc"]))
    return out


def _add_end_notes(members: list[dict], comments: list[str]) -> None:
    """Notes after the last member are kept with that member."""
    notes = [n for n in (plain_comment_note(c) for c in comments) if n]
    if notes and members:
        members[-1].setdefault("__notes__", []).extend(notes)


def parse_enum_body(body: list) -> dict | None:
    res = group_members(body, ",")
    if res is None:
        return None
    members, end_comments = res
    values = []
    for m in members:
        code = m["code"]
        if not code or code[0].kind != "ident":
            return None
        v: dict = {"name": code[0].text}
        if len(code) > 1:
            if code[1].text != "=":
                return None
            v["value"] = src(code[2:])
        values.append(member_common(m, v))
    _add_end_notes(values, end_comments)
    # Enumerators are keyed by name; an enumerator with nothing but a name
    # maps to null (`hipErrorTbd:`).
    enumerators: dict = {}
    for v in values:
        name = v.pop("name")
        if name in enumerators:
            raise HeaderImportError(f"duplicate enumerator {name}")
        enumerators[name] = v or None
    return enumerators


def parse_struct_body(body: list) -> list | None:
    res = group_members(body, ";")
    if res is None:
        return None
    members, end_comments = res
    fields = []
    for m in members:
        code = m["code"]
        texts = [t.text for t in code]
        if "{" in texts:
            f = nested_field(code)
            if f is None:
                return None
            fields.append(member_common(m, f))
            continue
        code = strip_comments(code)
        texts = [t.text for t in code]
        bits = None
        if ":" in texts:
            j = texts.index(":")
            bits = src(code[j + 1 :])
            code = code[:j]
        decl = parse_declarator(code) if "," not in texts else None
        if decl is None or decl["name"] is None:
            raise HeaderImportError(f"cannot import field {src(code)!r}")
        f = {"name": decl["name"], "type": decl["type"]}
        if "array" in decl:
            f["array"] = decl["array"]
        if bits is not None:
            f["bits"] = bits
        fields.append(member_common(m, f))
    _add_end_notes(fields, end_comments)
    return fields


def nested_field(code: list) -> dict | None:
    """A nested aggregate member: `struct [tag] {...} [name]` or an anonymous union.

    Returns `{"name": name, "struct"|"union": fields, "tag": tag}`; anonymous
    members are named after their keyword (`union`), which cannot clash with
    a field name.
    """
    words = strip_comments(code)
    kind = words[0].text
    if kind not in ("struct", "union"):
        return None
    lbrace = next(i for i, t in enumerate(code) if t.text == "{")
    rbrace = find_matching(code, lbrace)
    head = strip_comments(code[1:lbrace])
    tail = strip_comments(code[rbrace + 1 :])
    if len(head) > 1 or len(tail) > 1 or any(t.kind != "ident" for t in head + tail):
        return None
    inner = parse_struct_body(code[lbrace + 1 : rbrace])
    if inner is None:
        return None
    f = {"name": tail[0].text if tail else kind}
    if head:
        f["tag"] = head[0].text
    f[kind] = inner
    return f


# ----------------------------------------------------------------------------
# Stage 4: post passes.
# ----------------------------------------------------------------------------


def walk_lists(items: list):
    """Yields every item list in the tree (depth-first)."""
    yield items
    for it in items:
        for key in ("then", "else", "items"):
            if isinstance(it.get(key), list):
                yield from walk_lists(it[key])
        for br in it.get("elifs", []):
            yield from walk_lists(br["then"])


def fold_cplusplus_defaults(items: list) -> None:
    """Folds `#ifdef __cplusplus f(x = d) #else f(x) #endif` into one declaration.

    The generator emits `__dparm(d)` instead, which expands identically.
    """
    for lst in list(walk_lists(items)):
        for idx, it in enumerate(lst):
            if it.get("ifdef") != "__cplusplus" or "elifs" in it:
                continue
            then, other = it.get("then"), it.get("else")
            if not then or not other or len(then) != 1 or len(other) != 1:
                continue
            a, b = then[0], other[0]
            if "function" not in a or a.get("function") != b.get("function"):
                continue
            if len(a["params"]) != len(b["params"]):
                continue
            same = all(
                pa["type"] == pb["type"]
                and pa["name"] == pb["name"]
                and "default" not in pb
                for pa, pb in zip(a["params"], b["params"])
            )
            if not same or "body" in a or "template" in a:
                continue
            lst[idx] = dict(a)


def _group_info(item: dict) -> dict | None:
    if "__group_open__" in item:
        return item["__group_open__"]
    if list(item) == ["comment"]:
        return docs.parse_group_comment(item["comment"])
    return None


def _make_group(info: dict, items: list) -> dict:
    group = {"group": info["name"]}
    for key in ("title", "ingroup", "doc"):
        if info.get(key):
            group[key] = info[key]
    group["items"] = items
    return group


def build_groups(items: list) -> None:
    """Converts doxygen `@{` ... `@}` comment pairs into group items.

    A group whose `@}` sits inside a later `#if` block (GlobalDefs) is split:
    the part before the `#if` becomes one group item, and the part inside the
    `#if` becomes a continuation of the same group.
    """
    while (
        _pair_groups(items)
        or _split_straddling_group(items)
        or _close_at_branch_end(items)
    ):
        pass
    _drop_unpaired_markers(items)


def _drop_unpaired_markers(items: list) -> None:
    for lst in walk_lists(items):
        for it in list(lst):
            info = _group_info(it)
            if info is None:
                continue
            if info["kind"] == "open":
                raise HeaderImportError(f"unclosed doxygen group {info['name']}")
            print(f"warning: dropping unbalanced doxygen '@}}'", file=sys.stderr)
            lst.remove(it)


def _pair_groups(items: list) -> bool:
    for lst in walk_lists(items):
        opener = None
        for i, it in enumerate(lst):
            info = _group_info(it)
            if info and info["kind"] == "open":
                opener = (i, info)
            elif info and info["kind"] == "close" and opener is not None:
                oi, oinfo = opener
                lst[oi : i + 1] = [_make_group(oinfo, lst[oi + 1 : i])]
                return True
    return False


def _split_straddling_group(items: list) -> bool:
    for lst in walk_lists(items):
        for i, it in enumerate(lst):
            info = _group_info(it)
            if not info or info["kind"] != "open":
                continue
            for k in range(i + 1, len(lst)):
                branch = _branch_with_close(lst[k])
                if branch is None:
                    continue
                cont = {k2: v for k2, v in info.items() if k2 not in ("title", "doc")}
                branch.insert(0, {"__group_open__": cont})
                lst[i:k] = [_make_group(info, lst[i + 1 : k])]
                return True
    return False


def _close_at_branch_end(items: list, parent: list | None = None, pos: int = 0) -> bool:
    """Closes an unclosed group at the end of its list.

    Inside a conditional branch, the group continues after the conditional in
    the enclosing list (where its `@}` will be found, or the list ends).
    """
    for i, it in enumerate(items):
        info = _group_info(it)
        if info and info["kind"] == "open":
            items[i:] = [_make_group(info, items[i + 1 :])]
            if parent is not None:
                cont = {k: v for k, v in info.items() if k not in ("title", "doc")}
                parent.insert(pos + 1, {"__group_open__": cont})
            return True
    for i, it in enumerate(items):
        branches = [it.get("then"), it.get("else")]
        branches += [b["then"] for b in it.get("elifs", [])]
        for b in branches:
            if b and _close_at_branch_end(b, items, i):
                return True
        if "group" in it and _close_at_branch_end(it["items"]):
            return True
    return False


def _branch_with_close(item: dict) -> list | None:
    branches = [item.get("then"), item.get("else")]
    branches += [b["then"] for b in item.get("elifs", [])]
    for b in branches:
        if not b:
            continue
        depth = 0
        for it in b:
            info = _group_info(it)
            if info and info["kind"] == "open":
                depth += 1
            elif info and info["kind"] == "close":
                if depth == 0:
                    return b
                depth -= 1
    return None


def drop_name_echo_docs(items: list) -> None:
    """Removes doc lines that only repeat the declared name (doxygen shows it anyway)."""
    for lst in walk_lists(items):
        for it in lst:
            if "note" in it:
                continue
            kind = spec.item_kind(it)
            doc = it.get("doc")
            if kind in ("function", "group", "code") or not isinstance(doc, str):
                continue
            names = {it[kind], it.get("tag")} - {None}
            names |= {n[:-2] for n in names if n.endswith("_t")}
            names |= {f"struct {n}" for n in names}
            lines = doc.split("\n")
            if lines[0].strip() in names:
                lines = lines[1:]
                while lines and not lines[0].strip():
                    lines.pop(0)
            if lines:
                it["doc"] = "\n".join(lines)
            else:
                del it["doc"]


def attach_notes(items: list, container: dict | None = None) -> None:
    """Moves `note` items onto the following item (rendered as YAML comments).

    Notes at the end of a list stay with the last item of the list, or with
    the enclosing item when the list has nothing else (an empty group).
    """
    pending: list[str] = []
    out = []
    for it in items:
        if "note" in it:
            if it["note"] not in pending:
                pending.append(it["note"])
            continue
        if pending:
            it["__notes__"] = pending + it.get("__notes__", [])
            pending = []
        out.append(it)
        for key in ("then", "else", "items"):
            if isinstance(it.get(key), list):
                attach_notes(it[key], it)
        for br in it.get("elifs", []):
            attach_notes(br["then"], it)
    if pending:
        target = out[-1] if out else container
        if target is None:
            raise HeaderImportError(f"notes without an item to attach to: {pending}")
        target.setdefault("__notes__", []).extend(pending)
    items[:] = out


def _is_cxx_ifdef(item: dict) -> bool:
    return item.get("ifdef") == "__cplusplus" or item.get("if") == "__cplusplus"


def remove_language_plumbing(items: list) -> None:
    """Removes C/C++ compatibility plumbing; the generator re-creates it.

    - `#if __cplusplus <cstdint> #else <stdint.h>` include blocks become the C
      headers plus C++-only headers (`<utility>`).
    - `__HIP_NODISCARD` machinery becomes `nodiscard: true` on the enum.
    - `__dparm` definitions and `extern "C"` blocks are dropped.
    - `namespace hip_impl { ... }` becomes functions with `namespace`.
    - `#ifdef __cplusplus` around C++-only declarations is unwrapped, and
      `defined(__cplusplus) && X` conditions become `X`.
    """
    for lst in list(walk_lists(items)):
        out = []
        notes: list[str] = []  # notes of dropped items move to the next item
        for it in lst:
            replaced = _strip_plumbing(it)
            if not replaced:
                notes += it.get("__notes__", [])
                continue
            if notes:
                replaced[0]["__notes__"] = notes + replaced[0].get("__notes__", [])
                notes = []
            out += replaced
        lst[:] = out
    _merge_adjacent_groups(items)


def _strip_plumbing(it: dict) -> list:
    cxx_cond = _is_cxx_ifdef(it)
    then, other = it.get("then", []), it.get("else", [])
    if cxx_cond and other and all("include" in x for x in then + other):
        c_headers = [x["include"] for x in other]
        cxx_only = [x for x in then if not x["include"].endswith(".h>")]
        mapped = {_CXX_STD_HEADERS.get(h, h) for h in c_headers}
        extra = [x for x in cxx_only if x["include"] not in mapped]
        return [{"include": h} for h in c_headers] + extra
    defines = [x.get("define") for x in then + other]
    if "HIP_DEPRECATED" in defines or it.get("define") == "HIP_DEPRECATED_MSG":
        it.pop("__notes__", None)  # notes describe the macro, now generated
        return []
    if (
        (cxx_cond or "__cplusplus" in str(it.get("if", "")))
        and defines
        and all(d in ("__dparm", "__HIP_NODISCARD") for d in defines)
    ):
        return []
    if it.get("undef") == "__HIP_NODISCARD":
        return []
    if "__HIP_NODISCARD" in it.get("attributes", []):
        it["attributes"].remove("__HIP_NODISCARD")
        if not it["attributes"]:
            del it["attributes"]
        kind = next(iter(k for k in it if k != "__notes__"))
        it = (
            {k: v for k, v in it.items() if k in ("__notes__", kind)}
            | {"nodiscard": True}
            | {k: v for k, v in it.items() if k not in ("__notes__", kind)}
        )
        return [it]
    if cxx_cond and not other:
        code = [x.get("code", "") for x in then]
        if code and all(re.fullmatch(r'extern "C" \{|\}', c) for c in code):
            return []
        if len(then) == 1 and code[0].startswith("namespace "):
            return _namespace_functions(then[0])
        notes = it.get("__notes__")
        if notes:
            then[0]["__notes__"] = notes + then[0].get("__notes__", [])
        return then  # C++-only declarations: the generator guards them
    cond = it.get("if", "")
    m = re.fullmatch(r"defined\(__cplusplus\) && (.+)", cond)
    if m:
        it["if"] = m.group(1)
    return [it]


_CXX_STD_HEADERS = {"<limits.h>": "<climits>", "<stdint.h>": "<cstdint>",
                    "<stdlib.h>": "<cstdlib>"}  # fmt: skip


def _namespace_functions(code_item: dict) -> list:
    m = re.fullmatch(r"namespace (\w+) \{\n(.*)\n\}", code_item["code"], re.DOTALL)
    if not m:
        raise HeaderImportError(f"cannot import namespace block: {code_item['code']}")
    out = []
    for decl in m.group(2).strip().split("\n"):
        fn = code_item_from_text(decl.strip())
        if "function" not in fn:
            raise HeaderImportError(f"unsupported declaration in namespace: {decl}")
        fn = {"function": fn.pop("function"), "namespace": m.group(1), **fn}
        out.append(fn)
    return out


def code_item_from_text(text: str) -> dict:
    return code_item(text, None)


def parse_param_list(text: str) -> list:
    global _stmt_text
    _stmt_text = text
    params = parse_params(ctok.tokenize(text))
    if params is None:
        raise HeaderImportError(f"cannot parse parameters: {text}")
    return params


def _merge_adjacent_groups(items: list) -> None:
    """Merges a group with its continuation once nothing separates them."""
    for lst in list(walk_lists(items)):
        i = 0
        while i + 1 < len(lst):
            a, b = lst[i], lst[i + 1]
            if (
                "group" in a
                and "group" in b
                and a["group"] == b["group"]
                and "title" not in b
            ):
                a["items"] += b["items"]
                del lst[i + 1]
                continue
            i += 1


def import_dim3(items: list) -> None:
    """Imports `dim3` (C fields plus a C++ constructor) as a structured struct."""
    for lst in walk_lists(items):
        for i, it in enumerate(lst):
            code = it.get("code", "")
            if not code.startswith("typedef struct dim3 {"):
                continue
            m = re.search(
                r"#ifdef __cplusplus\n\s*((?:\w+ )*)dim3\((.*?)\)\s*:\s*(.*?)\s*\{\};?\n#endif",
                code,
                re.DOTALL,
            )
            if not m:
                raise HeaderImportError("unexpected dim3 layout")
            plain = code[: m.start()] + code[m.end() :]
            struct = code_item_from_text(plain)
            if "struct" not in struct:
                raise HeaderImportError("cannot import dim3 fields")
            params = parse_param_list(m.group(2))
            struct["constructor"] = {
                "specifiers": m.group(1).split(),
                "params": params,
                "initializers": " ".join(m.group(3).split()),
            }
            if "doc" in it:
                struct = {"struct": struct.pop("struct"), "doc": it["doc"], **struct}
            lst[i] = struct


_DEPRECATED_MARK_RE = re.compile(r"\s*\[Deprecated\](?=\s|$)")
_DEPRECATED_SENTENCE_RE = re.compile(r"^(.*?)\s*\bDeprecated\.\s*(.*)$", re.DOTALL)


def import_deprecation(items: list) -> None:
    """Turns the header's deprecation conventions into `deprecated` keys.

    The generator re-creates the conventions: `[Deprecated]` at the end of
    function briefs and group titles, and a "Deprecated. <message>" sentence
    in member docs.
    """
    for it, _ in spec.iter_items(items):
        if "function" in it and it.get("deprecated"):
            if "doc" in it:
                it["doc"] = _DEPRECATED_MARK_RE.sub("", it["doc"], count=1)
            for p in it["params"]:
                if "doc" in p:
                    p["doc"] = _DEPRECATED_MARK_RE.sub("", p["doc"])
        if "group" in it and _DEPRECATED_MARK_RE.search(it.get("title", "")):
            ordered = {}
            for k, v in it.items():
                ordered[k] = _DEPRECATED_MARK_RE.sub("", v) if k == "title" else v
                if k == "title":
                    ordered["deprecated"] = True
            it.clear()
            it.update(ordered)
        for member in it.get("fields", []):
            _member_deprecation(member)
        for member in (it.get("enumerators") or {}).values():
            if member:
                _member_deprecation(member)


def _member_deprecation(member: dict) -> None:
    notes = member.get("__notes__", [])
    if "Deprecated" in notes:
        notes.remove("Deprecated")
        if not notes:
            del member["__notes__"]
        member["deprecated"] = True
    m = _DEPRECATED_SENTENCE_RE.match(member.get("doc", ""))
    if m:
        before, message = m.groups()
        if before:
            member["doc"] = before
        else:
            del member["doc"]
        member["deprecated"] = message or True


def structure_docs(items: list) -> None:
    """Splits the raw doc text of types, macros and groups into `doc`/`doxygen`.

    Functions are structured when they are imported (their `@param` docs go to
    the parameters). A group's `ingroup` moves into its `doxygen`.
    """
    for it, _ in spec.iter_items(items):
        if "function" in it:
            continue
        raw = it.get("doc")
        ingroup = it.pop("ingroup", None)
        if not isinstance(raw, str) and ingroup is None:
            continue
        sections = docs.parse_doxygen(raw) if isinstance(raw, str) else {}
        if sections.pop("_params", None):
            raise HeaderImportError(f"@param outside a function: {raw!r}")
        if ingroup is not None:
            sections["ingroup"] = ingroup
        new = docs.split_doc(sections)
        # Keep the key order: doc/doxygen where `doc` was (or after `title`).
        ordered: dict = {}
        anchor = next(
            k for k in ("doc", "deprecated", "title", spec.item_kind(it)) if k in it
        )
        for k, v in it.items():
            if k != "doc":
                ordered[k] = v
            if k == anchor:
                ordered.update(new)
        it.clear()
        it.update(ordered)


def params_to_mappings(items: list) -> None:
    """Writes parameter lists as mappings keyed by parameter name (the spec form)."""
    for it, _ in spec.iter_items(items):
        for owner in (it, it.get("constructor")):
            if not owner or "params" not in owner:
                continue
            params = owner["params"]
            if not params:
                del owner["params"]
                continue
            mapping = {}
            for p in params:
                name = p.pop("name")
                if not name or name in mapping:
                    raise HeaderImportError(f"unnamed or duplicate parameter in {it}")
                mapping[name] = p
            owner["params"] = mapping


def fields_to_mappings(items: list) -> None:
    """Writes struct/union fields as mappings keyed by field name (the spec form)."""
    for it, _ in spec.iter_items(items):
        if "fields" in it:
            it["fields"] = _fields_mapping(it["fields"])


def _fields_mapping(fields: list) -> dict:
    mapping = {}
    for f in fields:
        name = f.pop("name")
        if name in mapping:
            raise HeaderImportError(f"duplicate field {name}")
        for kind in ("struct", "union"):
            if kind in f:
                f[kind] = _fields_mapping(f[kind])
        if name in ("struct", "union"):
            # Anonymous member: its value is the field mapping itself.
            if set(f) - {name, "__notes__"}:
                raise HeaderImportError(f"anonymous {name} with {sorted(f)}")
            inner = f[name]
            if f.get("__notes__"):
                inner = {"__notes__": f["__notes__"], **inner}
            f = inner
        mapping[name] = f
    return mapping


# ----------------------------------------------------------------------------
# Driver
# ----------------------------------------------------------------------------


# The header's C++-only overloads, found before they are dropped.
_OVERLOADS: set[int] = set()


def find_overloads(items: list) -> set[int]:
    """Ids of functions that overload an earlier one (see spec.check_no_overloads)."""
    seen: dict[str, list[tuple[tuple, list[str]]]] = {}
    out = set()
    for item, conds in spec.iter_items(items):
        if "function" not in item or "template" in item or "namespace" in item:
            continue
        types = [p["type"] for p in (item.get("params") or {}).values()]
        for prev_conds, prev_types in seen.get(item["function"], []):
            compatible = conds[: len(prev_conds)] == prev_conds or (
                prev_conds[: len(conds)] == conds
            )
            if compatible and types != prev_types:
                out.add(id(item))
        seen.setdefault(item["function"], []).append((conds, types))
    return out


def _not_api(item: dict) -> bool:
    """What belongs to the hand-written headers rather than to the API spec.

    - includes, `#error`s and GENERIC_GRID_LAUNCH (amd_detail/host_defines.h
      defines it): hip_runtime_api.h;
    - `#pragma GCC visibility`: hip_runtime_api.h;
    - the legacy anonymous enum of HIP_SUCCESS, ...: hip_runtime_api.h;
    - C++ wrappers (templates, overloads) and the leftover
      hip_impl::hip_init: hip_runtime_api_cxx.h.
    """
    if any(k in item for k in ("include", "error", "pragma", "constants")):
        return True
    if item.get("ifndef") == "GENERIC_GRID_LAUNCH":
        return True
    if "function" in item:
        return "template" in item or "namespace" in item or id(item) in _OVERLOADS
    return False


def remove_header_plumbing(items: list) -> list:
    """Drops what is not API (see _not_api); conditionals and groups left empty too."""
    out = []
    for item in items:
        if _not_api(item):
            continue
        if (
            item.get("typedef") == "hipDeviceProp_t"
            and item["type"] == "hipDeviceProp_tR0000"
        ):
            # hip_deprecated.h, which defines it, is included after the common types.
            item["type"] = "struct hipDeviceProp_tR0000"
        for key in ("items", "then", "else"):
            if key in item:
                item[key] = remove_header_plumbing(item[key])
        if "elifs" in item:
            item["elifs"] = [
                {**b, "then": remove_header_plumbing(b["then"])} for b in item["elifs"]
            ]
            item["elifs"] = [b for b in item["elifs"] if b["then"]]
            if not item["elifs"]:
                del item["elifs"]
        if "else" in item and not item["else"]:
            del item["else"]
        if any(k in item for k in ("if", "ifdef", "ifndef")):
            if not item["then"] and not item.get("elifs") and not item.get("else"):
                continue
        if "group" in item and not item["items"] and item.get("_had_items"):
            continue
        item.pop("_had_items", None)
        out.append(item)
    return out


def _mark_nonempty_groups(items: list) -> None:
    for item, _ in spec.iter_items(items):
        if "group" in item and item.get("items"):
            item["_had_items"] = True


def array_types(items: list) -> None:
    """`type: char` + `array: '[256]'` -> `type: char[256]`."""

    def fields(mapping):
        for name, f in (mapping or {}).items():
            if name in ("struct", "union"):
                fields(f)
            elif isinstance(f, dict):
                if isinstance(f.get("array"), str):
                    f["type"] += f.pop("array")
                for k in ("struct", "union"):
                    if isinstance(f.get(k), dict):
                        fields(f[k])

    for item, _ in spec.iter_items(items):
        if "struct" in item or "union" in item:
            fields(item.get("fields"))


def public_names(items: list) -> None:
    """Names types by their own name (the tag); `public_name` is the typedef name.

    `struct: hipX_t, tag: hipX_st` -> `struct: hipX_st, public_name: hipX_t`;
    a nested `tag: T, struct: {...}` -> `struct: T, fields: {...}`.
    """

    def swap(d: dict, kind: str) -> None:
        old = dict(d)
        d.clear()
        for k, v in old.items():
            if k == kind:
                d[kind] = old["tag"]
                d["public_name"] = v
            elif k != "tag":
                d[k] = v

    def nested(mapping):
        for name, f in list((mapping or {}).items()):
            if name in ("struct", "union"):
                nested(f)
                continue
            if not isinstance(f, dict):
                continue
            kind = next((k for k in ("struct", "union") if k in f), None)
            if kind:
                nested(f[kind])
                if "tag" in f:
                    old = dict(f)
                    f.clear()
                    for k, v in old.items():
                        if k == "tag":
                            f[kind] = old["tag"]
                            f["fields"] = old[kind]
                        elif k != kind:
                            f[k] = v

    for item, _ in spec.iter_items(items):
        kind = spec.item_kind(item)
        if kind in ("struct", "union", "enum"):
            if "tag" in item:
                swap(item, kind)
            if kind != "enum":
                nested(item.get("fields"))


def group_opaque_handles(group: dict, defined: set[str]) -> None:
    """Moves the typedefs of opaque handles (`typedef struct ihipX* hipX_t;`)
    to the top of the group, in order. Their notes stay with the next item."""
    items = group["items"]
    opaque: list = []
    names: set[str] = set()
    for it in items:
        if "typedef" not in it:
            continue
        m = re.fullmatch(r"struct (\w+)\s*\*?|void\s*\*|(\w+)\s*\*", it["type"])
        if m and (
            (m.group(1) and m.group(1) not in defined)
            or it["type"].startswith("void")
            or (m.group(2) and m.group(2) in names)
        ):
            opaque.append(it)
            names.add(it["typedef"])
    rest = [it for it in items if not any(it is o for o in opaque)]
    for i, it in enumerate(items):
        if any(it is o for o in opaque) and it.get("__notes__"):
            nxt = next(x for x in items[i + 1 :] if not any(x is o for o in opaque))
            nxt["__notes__"] = it.pop("__notes__") + nxt.get("__notes__", [])
    opaque[0]["__notes__"] = ["Opaque handles to objects of the HIP runtime."]
    group["items"] = opaque + rest


def import_header(path: Path) -> dict:
    # The header has includes and `#error`s, which are not part of a spec: they
    # are imported as items of these kinds, then dropped (remove_header_plumbing).
    kinds = dict(spec.ITEM_KINDS)
    spec.ITEM_KINDS.update(include=set(), error=set(), pragma=set(), constants=set())
    try:
        return _import_header(path)
    finally:
        spec.ITEM_KINDS.clear()
        spec.ITEM_KINDS.update(kinds)


def _import_header(path: Path) -> dict:
    text = path.read_text()
    segments = SegmentLexer(text).run()
    tree = TreeBuilder(segments).build()
    for part in ("items", "epilogue"):
        fold_cplusplus_defaults(tree[part])
        build_groups(tree[part])
        import_dim3(tree[part])
        remove_language_plumbing(tree[part])
        drop_name_echo_docs(tree[part])
        attach_notes(tree[part])
        import_deprecation(tree[part])
        structure_docs(tree[part])
        params_to_mappings(tree[part])
        fields_to_mappings(tree[part])
    # The epilogue (after the include guard) only has includes.
    items = tree["items"] + tree.pop("epilogue")
    _OVERLOADS.clear()
    _OVERLOADS.update(find_overloads(items))
    _mark_nonempty_groups(items)
    items = remove_header_plumbing(items)
    array_types(items)
    public_names(items)
    tree["items"] = items
    return tree


SPEC_FILE_HEADER = """\
# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
#
# HIP API specification, the source of truth for the HIP runtime API. After
# editing, regenerate with projects/hip/tools/hipapigen/hipapigen.py.
# See projects/hip/api/README.md for the schema.

"""

TOP_FILE_COMMENT = """\
# The HIP runtime API, one file per doxygen group, in declaration order. Only
# this file imports. Files not marked `shared: true` describe the API that the
# HIP runtime implements; other platforms provide it in their own way.
"""

AMD_ONLY = "defined(__HIP_PLATFORM_AMD__) && !defined(__HIP_PLATFORM_NVIDIA__)"


def write_spec(tree: dict, out_dir: Path, name: str) -> list[Path]:
    """Writes the spec: a top-level file that imports one file per doxygen group.

    Groups outside the AMD platform condition are shared by all platforms;
    the others are the API that the HIP runtime implements. A group that
    nests other groups (e.g. "HIP API") gets a file of its own, without them:
    they say they belong to it (`ingroup`).
    """
    files: list[tuple[str, dict]] = []
    used: set[str] = set()

    def add(group: dict, shared: bool, parent: str | None = None) -> None:
        if "group" not in group:
            raise HeaderImportError(f"not in a doxygen group: {sorted(group)}")
        if parent:
            group = _with_ingroup(group, parent)
        children = []
        if _is_group_container(group):
            children = group["items"]
            group = {**group, "items": []}
        fname = group["group"] + ("" if shared or group["group"] not in used else "AMD")
        if fname in used:
            raise HeaderImportError(f"group {fname} is split out twice")
        used.add(fname)
        if shared:
            group = _insert_before(group, "items", "shared", True)
        files.append((f"{name}/{fname}.yaml", group))
        for child in children:
            add(child, shared, parent=group["group"])

    for item in tree["items"]:
        if "group" in item:
            add(item, shared=True)
        elif (
            item.get("if") == AMD_ONLY and not item.get("elifs") and "else" not in item
        ):
            for sub in item["then"]:
                add(sub, shared=False)
        else:
            raise HeaderImportError(f"unexpected top-level item: {sorted(item)}")

    out_dir.mkdir(parents=True, exist_ok=True)
    (out_dir / name).mkdir(exist_ok=True)
    defined = {
        it[spec.item_kind(it)]
        for it, _ in spec.iter_items(tree["items"])
        if "struct" in it or "union" in it
    }
    written = []
    for rel, group in files:
        if rel.endswith("AMD.yaml"):
            group_opaque_handles(group, defined)
        path = out_dir / rel
        path.write_text(SPEC_FILE_HEADER + spec.dump_yaml(group))
        written.append(path)
    path = out_dir / f"{name}.yaml"
    imports = {"items": [{"import": rel} for rel, _ in files]}
    path.write_text(SPEC_FILE_HEADER + TOP_FILE_COMMENT + spec.dump_yaml(imports))
    written.append(path)
    return written


def _insert_before(d: dict, key: str, new_key: str, value) -> dict:
    out = {}
    for k, v in d.items():
        if k == key:
            out[new_key] = value
        out[k] = v
    return out


def _with_ingroup(group: dict, parent: str) -> dict:
    doxygen = dict(group.get("doxygen") or {})
    if doxygen.get("ingroup") not in (parent, [parent]):
        doxygen["ingroup"] = parent
    if "doxygen" in group:
        return {**group, "doxygen": doxygen}
    return _insert_before(group, "items", "doxygen", doxygen)


def _is_group_container(group: dict) -> bool:
    """True for groups that mostly nest several other groups (e.g. "HIP API")."""
    direct = nested = subgroups = 0
    for it in group["items"]:
        if "group" in it:
            n = sum(1 for x, _ in spec.iter_items(it["items"]) if "function" in x)
            nested += n
            subgroups += n > 0
        else:
            direct += sum(1 for x, _ in spec.iter_items([it]) if "function" in x)
    return subgroups > 1 and nested > direct


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("header", type=Path, help="Existing header to import")
    parser.add_argument("out_dir", type=Path, help="Output directory for the YAML spec")
    parser.add_argument(
        "--name", default=None, help="Spec name (defaults to header stem)"
    )
    args = parser.parse_args(argv)
    tree = import_header(args.header)
    write_spec(tree, args.out_dir, args.name or args.header.stem)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
