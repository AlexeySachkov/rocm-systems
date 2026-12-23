# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Doxygen comment handling: parsing comments into spec fields and rendering them back."""

import re
import textwrap

_PARAM_RE = re.compile(
    r"[@\\]param\s*(\[\s*([a-z, ]+?)\s*\])?\s+(\w+|\.\.\.)[ \t]*(.*)", re.DOTALL
)
_TAG_RE = re.compile(r"[@\\](\w+|\{|\})")
_DIRS = {
    "in": "in",
    "out": "out",
    "in,out": "inout",
    "inout": "inout",
    "out,in": "inout",
}
# Text width inside a ` * ` doc block for 100-column headers.
DOC_WIDTH = 97
DIR_TEXT = {"in": "[in]", "out": "[out]", "inout": "[in,out]"}


def comment_to_text(comment: str) -> str:
    """Strips comment markers from a doxygen comment, returning its text lines."""
    if comment.startswith("//"):
        lines = []
        for line in comment.split("\n"):
            line = line.strip()
            line = re.sub(r"^///?<?", "", line)
            lines.append(line[1:] if line.startswith(" ") else line)
        return _trim(lines)
    body = comment
    body = re.sub(r"^/\*[*!]?<?", "", body)
    body = re.sub(r"\*/$", "", body)
    lines = []
    for line in body.split("\n"):
        stripped = line.lstrip()
        if stripped.startswith("*"):
            stripped = stripped[1:]
            if stripped.startswith(" "):
                stripped = stripped[1:]
            lines.append(stripped)
        else:
            lines.append(stripped)
    return _trim(lines)


def _trim(lines: list[str]) -> str:
    lines = [l.rstrip() for l in lines]
    while lines and not lines[0].strip():
        lines.pop(0)
    while lines and not lines[-1].strip():
        lines.pop()
    # Collapse runs of blank lines.
    out: list[str] = []
    for l in lines:
        if not l and out and not out[-1]:
            continue
        out.append(l)
    return "\n".join(out)


def unwrap(text: str) -> str:
    """Joins hard-wrapped lines of a short doc into one paragraph.

    Text with list items or indented lines is returned unchanged.
    """
    lines = text.split("\n")
    block = r"\s|[-*+]\s|\d+\.\s|[@\\](?!(p|c|a|b|e|em|ref)\b)"
    if any(re.match(block, l) for l in lines[1:]) or "" in lines:
        return text
    return " ".join(text.split())


def wrap(text: str, width: int) -> list[str]:
    """Wraps a paragraph doc to `width` columns, keeping explicit line structure."""
    out: list[str] = []
    for line in text.split("\n"):
        out += textwrap.wrap(
            line, width, break_long_words=False, break_on_hyphens=False
        ) or [""]
    return out


def text_to_block_comment(text: str, indent: str = "") -> str:
    """Renders text lines as a `/** ... */` doxygen block."""
    out = [indent + "/**"]
    for line in text.split("\n"):
        out.append(indent + (" * " + line if line else " *"))
    out.append(indent + " */")
    return "\n".join(out)


# Doxygen top-level commands that the spec models, in output order. `doc` is
# an alias of `brief`; parameter docs live on the parameters.
DOXYGEN_KEYS = ("brief", "tparam", "returns", "details", "note", "warning", "bug", "see",
                "ingroup")  # fmt: skip
# Commands that may appear several times; their value is a string or a list.
REPEATABLE_KEYS = {"tparam", "note", "warning", "bug", "see", "ingroup"}
_TAG_ALIASES = {"return": "returns", "sa": "see"}


def parse_doxygen(text: str) -> dict:
    """Splits doxygen text into its top-level command sections.

    Returns a mapping with the keys of DOXYGEN_KEYS that occur, plus
    `_params` (parsed `@param` entries) when there are any. A command section
    extends to the next command or a blank line, like doxygen paragraphs.
    Untagged text is `details`; without `@brief`, its first paragraph becomes
    the brief. `@code` blocks are kept verbatim inside their section.
    """
    found: dict[str, list[list[str]]] = {}
    details: list[str] = []
    params: list[dict] = []
    cur: list[str] | None = None  # lines of the section being continued
    in_code = False
    for line in text.split("\n"):
        s = line.strip()
        if in_code:
            (cur if cur is not None else details).append(line)
            in_code = not re.search(r"[@\\]endcode\b", s)
            continue
        if re.search(r"[@\\]code\b", s) and not re.search(r"[@\\]endcode\b", s):
            in_code = True
        if not s:
            cur = None
            details.append("")
            continue
        tag = _TAG_RE.match(s)
        name = _TAG_ALIASES.get(tag.group(1), tag.group(1)) if tag else None
        if name == "param":
            m = _PARAM_RE.match(s)
            if not m:
                raise ValueError(f"cannot parse {s!r}")
            p = {"name": m.group(3), "doc": [m.group(4).strip()]}
            if m.group(2):
                d = re.sub(r"\s+", "", m.group(2))
                if d not in _DIRS:
                    raise ValueError(f"unknown param direction {m.group(2)!r}")
                p["dir"] = _DIRS[d]
            params.append(p)
            cur = p["doc"]
            continue
        if name == "details":
            cur = details
            details.append(s[tag.end() :].strip())
            continue
        if name in DOXYGEN_KEYS and not (name == "brief" and "brief" in found):
            # `@brief:` is a common typo for `@brief`.
            cur = [s[tag.end() :].lstrip(":").strip()]
            found.setdefault(name, []).append(cur)
            continue
        (cur if cur is not None else details).append(line if cur is None else s)
    out: dict = {}
    for key, texts in found.items():
        values = [_join(t) for t in texts]
        out[key] = values[0] if len(values) == 1 else values
    body = textwrap.dedent(_trim(details))
    if body and "brief" not in out:
        first, _, rest = body.partition("\n\n")
        if not re.search(r"[@\\]code\b|^\s*[-*]\s", first, re.M):
            out["brief"] = unwrap(first)
            body = rest.strip("\n")
    if body:
        out["details"] = body
    if params:
        out["_params"] = [{**p, "doc": _join(p["doc"])} for p in params]
    return out


def _join(lines: list[str]) -> str:
    return unwrap("\n".join(lines).strip())


def split_doc(sections: dict) -> dict:
    """Spec keys for parsed sections: `doc` (the brief) and `doxygen` (the rest)."""
    out: dict = {}
    rest = {k: v for k, v in sections.items() if k not in ("brief", "_params")}
    if "brief" in sections:
        out["doc"] = sections["brief"]
    if rest:
        out["doxygen"] = {k: rest[k] for k in DOXYGEN_KEYS if k in rest}
    return out


def attach_param_docs(sections: dict, params: list[dict]) -> None:
    """Moves parsed `@param` docs onto the matching signature parameters."""
    for pd in sections.pop("_params", []):
        target = next((p for p in params if p.get("name") == pd["name"]), None)
        if target is None or "doc" in target:
            raise ValueError(f"@param {pd['name']} does not match a parameter")
        if "dir" in pd:
            target["dir"] = pd["dir"]
        target["doc"] = pd["doc"]


def render_doxygen(
    item: dict, params: list[dict] = (), brief_suffix: str = ""
) -> str | None:
    """Doxygen text for an item's `doc`/`doxygen` (and parameter docs)."""
    dox = dict(item.get("doxygen") or {})
    brief = item.get("doc", dox.pop("brief", None))
    sections: list[list[str]] = []
    if brief is not None:
        sections.append(_tagged("@brief", brief + brief_suffix))
    for key in DOXYGEN_KEYS[1:]:
        if key == "returns":
            plines: list[str] = []
            for p in params:
                if "doc" not in p and "dir" not in p:
                    continue
                head = "@param" + (" " + DIR_TEXT[p["dir"]] if "dir" in p else "")
                plines += _tagged(f"{head} {p.get('name') or ''}", p.get("doc", ""))
            if plines:
                sections.append(plines)
        if key not in dox:
            continue
        if key == "details":
            sections.append(dox["details"].split("\n"))
            continue
        if key == "returns" and isinstance(dox[key], list):
            # Error codes: a cross-linked "Return values" table.
            lines = []
            for entry in dox[key]:
                code, when = error_entry(entry)
                lines += (
                    _tagged(f"@retval #{code}", when) if when else [f"@retval #{code}"]
                )
            sections.append(lines)
            continue
        values = dox[key] if isinstance(dox[key], list) else [dox[key]]
        for v in values:
            sections.append(_tagged(f"@{key}", v))
    if not sections:
        return None
    lines: list[str] = []
    for sec in sections:
        if lines:
            lines.append("")
        lines += sec
    return "\n".join(lines)


def error_entry(entry) -> tuple[str, str | None]:
    """(code, when) of a `returns` list entry: `code` or `{code, when}`."""
    if isinstance(entry, str):
        return entry, None
    return entry["code"], entry.get("when")


def _tagged(tag: str, text: str) -> list[str]:
    """Renders `@tag text`, wrapping paragraph text to the header column limit."""
    if "\n" in text:
        parts = text.split("\n")
        return [(tag + " " + parts[0]).rstrip()] + parts[1:]
    lines = textwrap.wrap(
        tag + " " + text, DOC_WIDTH, break_long_words=False, break_on_hyphens=False
    )
    return lines or [tag]


def parse_group_comment(comment: str) -> dict | None:
    """Recognizes doxygen group open (`@defgroup`/`@addtogroup X Title @{`) and close (`@}`)."""
    text = comment_to_text(comment) if comment.startswith("/*") else None
    if text is None:
        return None
    if text.strip() == "@}":
        return {"kind": "close"}
    m = re.search(r"[@\\](?:defgroup|addtogroup)[ \t]+(\w+)[ \t]*([^\n]*)", text)
    if not m and "@{" in text:
        # `@ingroup X` + `@{` adds the following declarations to group X.
        m = re.search(r"[@\\]ingroup[ \t]+(\w+)[ \t]*()", text)
    if not m or "@{" not in text:
        return None
    rest = (text[: m.start()] + text[m.end() :]).replace("@{", "", 1)
    if "@}" in rest or re.search(r"[@\\](defgroup|addtogroup)", rest):
        return None
    info = {
        "kind": "open",
        "name": m.group(1),
        "title": m.group(2).replace("@{", "").strip(),
    }
    parent = re.search(r"[@\\]ingroup[ \t]+(\w+)[ \t]*\n?", rest)
    if parent:
        info["ingroup"] = parent.group(1)
        rest = rest[: parent.start()] + rest[parent.end() :]
    # Separator lines (`-----`) are decoration, not documentation.
    lines = [l for l in rest.split("\n") if not re.fullmatch(r"\s*[-=*]{3,}\s*", l)]
    info["doc"] = textwrap.dedent(_trim(lines))
    return info


def render_group_open(group: dict, continued: bool) -> str:
    """`@defgroup` for the first occurrence of a group, `@addtogroup` to continue it.

    A continuation repeats the group's title if it has one.
    """
    if continued:
        lines = [f"@addtogroup {group['group']} {group.get('title', '')}".rstrip()]
    else:
        title = group.get("title", "") + (
            " [Deprecated]" if group.get("deprecated") else ""
        )
        lines = [f"@defgroup {group['group']} {title}".rstrip()]
    lines.append("@{")
    body = render_doxygen(group)
    if body:
        lines += body.split("\n")
    return text_to_block_comment("\n".join(lines))


def render_group_close() -> str:
    return "/**\n * @}\n */"
