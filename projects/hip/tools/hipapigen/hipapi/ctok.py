# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Minimal C/C++ tokenizer shared by the importer and the verifier.

This is not a full C++ lexer. It is just good enough to split HIP API
declarations into tokens while keeping comments as separate tokens.
"""

import re
from dataclasses import dataclass

_TOKEN_RE = re.compile(
    r"""
    (?P<ws>[ \t\r\f\v]+|\\\n)
  | (?P<nl>\n)
  | (?P<comment>//[^\n]*|/\*.*?\*/)
  | (?P<string>[uUL]?R?"(?:\\.|[^"\\\n])*")
  | (?P<char>[uUL]?'(?:\\.|[^'\\\n])*')
  | (?P<number>\.?[0-9](?:[eEpP][+-]|[0-9a-zA-Z_.'])*)
  | (?P<ident>[A-Za-z_][A-Za-z_0-9]*)
  | (?P<punct>\.\.\.|<<=|>>=|->\*|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^!=<>]=|\#\#|[{}\[\]()<>;:,.?~!%^&*+\-=/|\#])
    """,
    re.VERBOSE | re.DOTALL,
)


@dataclass
class Token:
    kind: str  # ident, number, string, char, punct, comment
    text: str
    line: int  # 0-based line offset relative to the start of the tokenized text
    nl_before: bool = False  # a newline separates this token from the previous one
    pos: int = 0  # offset of the token in the tokenized text
    end: int = 0

    def is_doc_trailing(self) -> bool:
        return self.kind == "comment" and (
            self.text.startswith("///<") or self.text.startswith("/**<")
        )


def tokenize(text: str, keep_comments: bool = True) -> list[Token]:
    tokens: list[Token] = []
    pos = 0
    line = 0
    nl_before = False
    while pos < len(text):
        m = _TOKEN_RE.match(text, pos)
        if not m:
            raise ValueError(f"Cannot tokenize near: {text[pos:pos + 40]!r}")
        kind = m.lastgroup
        tok_text = m.group()
        if kind == "nl":
            nl_before = True
        elif kind == "ws":
            pass
        elif kind == "comment" and not keep_comments:
            pass
        else:
            tokens.append(Token(kind, tok_text, line, nl_before, m.start(), m.end()))
            nl_before = False
        line += tok_text.count("\n")
        pos = m.end()
    return tokens


_WORDISH = ("ident", "number", "string", "char")


def join_tokens(tokens: list[Token]) -> str:
    """Joins type tokens back into a canonically spaced string.

    Spacing follows the clang-format Google style used by the HIP headers:
    pointer/reference markers bind to the type ("void* p"), no spaces inside
    parentheses or around "::", "void (*)(int)" for function pointers.
    """
    out = ""
    for i, tok in enumerate(tokens):
        if tok.kind == "comment":
            raise ValueError(f"Unexpected comment in declaration: {tok.text}")
        if i > 0:
            nxt = tokens[i + 1].text if i + 1 < len(tokens) else None
            if _needs_space(tokens[i - 1], tok, nxt):
                out += " "
        out += tok.text
    return out


def _needs_space(prev: Token, tok: Token, nxt: str | None) -> bool:
    p, t = prev.text, tok.text
    if p in ("(", "[", "::", "<") or t in (")", "]", ",", ";", "::", "[", "<", ">"):
        return False
    if t == "(":
        return prev.kind in _WORDISH and nxt == "*"
    if t in ("*", "&", "&&"):
        return p == ","
    if p == ",":
        return True
    return tok.kind in _WORDISH and (
        prev.kind in _WORDISH or p in ("*", "&", "&&", ")", ">")
    )


def collapse_ws(text: str) -> str:
    """Collapses whitespace runs outside of string literals into single spaces."""
    out = []
    for tok in tokenize(text):
        if tok.kind == "comment":
            raise ValueError(f"Unexpected comment: {tok.text}")
    parts = re.split(r'("(?:\\.|[^"\\])*")', text)
    for i, part in enumerate(parts):
        out.append(part if i % 2 else re.sub(r"\s+", " ", part))
    return "".join(out).strip()


def code_tokens(text: str) -> list[str]:
    """Returns token texts with comments dropped, for comparisons."""
    return [t.text for t in tokenize(text, keep_comments=False)]
