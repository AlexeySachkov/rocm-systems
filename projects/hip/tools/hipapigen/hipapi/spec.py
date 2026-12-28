# Copyright (c) Advanced Micro Devices, Inc., or its affiliates.
#
# SPDX-License-Identifier: MIT
"""Loading, validating and writing HIP API YAML specs.

A spec is a tree of *items*. Every item is a mapping whose kind is given by the
first key present from ITEM_KINDS (e.g. `function: hipMalloc`). Large specs can
be split across files: an item `{import: relative/path.yaml}` is replaced by
the item(s) stored in that file.

A spec describes the API only: it has no includes and does not know which
headers are generated from it (the generator's command line decides).
"""

import re
from pathlib import Path

import yaml

from .docs import DOXYGEN_KEYS, REPEATABLE_KEYS

# kind -> allowed keys (besides the kind key itself)
ITEM_KINDS: dict[str, set[str]] = {
    "function": {
        "export",
        "per_thread_stream",
        "specifiers",
        "deprecated",
        "attributes",
        "return_type",
        "params",
        "doc",
        "doxygen",
        "body",
    },
    "enum": {
        "public_name",
        "c_typedef",
        "nodiscard",
        "attributes",
        "base",
        "doc",
        "doxygen",
        "enumerators",
    },
    "struct": {
        "public_name",
        "c_typedef",
        "size",
        "doc",
        "doxygen",
        "fields",
        "constructor",
    },
    "union": {"public_name", "c_typedef", "doc", "doxygen", "fields"},
    "typedef": {"type", "doc", "doxygen"},
    "define": {"params", "value", "deprecated", "doc", "doxygen"},
    "undef": set(),
    "if": {"then", "elifs", "else"},
    "ifdef": {"then", "elifs", "else"},
    "ifndef": {"then", "elifs", "else"},
    "group": {"title", "deprecated", "doc", "doxygen", "items"},
    # A titled, documented list of items that is not a doxygen group: the
    # generated header shows only its items.
    "section": {"title", "doc", "items"},
    "import": set(),
}

TOP_LEVEL_KEYS = {"items"}
PARAM_KEYS = {"type", "default", "dir", "doc"}
FIELD_KEYS = {"type", "bits", "anonymous", "doc", "deprecated"}
NESTED_FIELD_KEYS = {"struct", "union", "fields", "anonymous", "doc", "deprecated"}
ENUMERATOR_KEYS = {"value", "doc", "deprecated"}
CONSTRUCTOR_KEYS = {"specifiers", "params", "initializers"}


class SpecError(Exception):
    pass


class _Loader(yaml.SafeLoader):
    """Safe loader that keeps integer scalars as written.

    `value: 0x80000000` is an integer in YAML, but its spelling matters for
    the generated header (hex flags stay hex), so it is loaded as the string
    "0x80000000".
    """


_Loader.add_constructor(
    "tag:yaml.org,2002:int", lambda loader, node: loader.construct_scalar(node)
)


def _construct_mapping(loader: _Loader, node: yaml.MappingNode, deep: bool = False):
    # Names are keys (enumerators, parameters, fields): a repeated key must be
    # an error, not silently replace the first one.
    seen = set()
    for key_node, _ in node.value:
        key = loader.construct_object(key_node, deep=True)
        if key in seen:
            raise SpecError(
                f"line {key_node.start_mark.line + 1}: duplicate key {key!r}"
            )
        seen.add(key)
    return yaml.SafeLoader.construct_mapping(loader, node, deep)


_Loader.add_constructor(
    "tag:yaml.org,2002:map",
    lambda loader, node: dict(_construct_mapping(loader, node, deep=False)),
)


def _load_yaml(path: Path):
    return yaml.load(path.read_text(), Loader=_Loader)


def item_kind(item: dict) -> str:
    for key in item:
        if key in ITEM_KINDS:
            return key
    raise SpecError(f"item has no known kind: {sorted(item)}")


# ----------------------------------------------------------------------------
# Loading
# ----------------------------------------------------------------------------


def load_spec(path: Path) -> dict:
    """Loads a spec, resolving `import` items, and validates it.

    Returns the spec with `items`, the items of all files in order, and
    `files`: for each imported file, its `path`, whether it is `shared` by all
    platforms, `compiler_abi` or `phased_out`, and its `item`.
    """
    path = Path(path)
    root = _load_yaml(path)
    if not isinstance(root, dict) or "items" not in root:
        raise SpecError(f"{path}: top level must be a mapping with an 'items' key")
    extra = set(root) - TOP_LEVEL_KEYS
    if extra:
        raise SpecError(f"{path}: unknown top-level keys {sorted(extra)}")
    root["files"] = _resolve(root["items"] or [], path.parent, path)
    root["items"] = [f["item"] for f in root["files"]]
    validate_items(root["items"], path.name)
    check_error_codes(root["items"], path.name)
    check_no_overloads(root["items"], path.name)
    return root


def _resolve(items: list, base: Path, origin: Path) -> list[dict]:
    """Resolves the imports of the top-level file.

    The top-level file only imports. Each imported file holds one item
    (typically a doxygen group, with its documentation) and imports nothing.
    `shared: true` at the top of a file says that its declarations are shared
    by all platforms; the other files describe the API that the HIP runtime
    implements (other platforms provide it in their own way). `compiler_abi:
    true` says that its functions are called by the code the compiler
    generates, not by programs: no header declares them. `phased_out: true`
    says that the HIP runtime no longer implements nor exports its functions,
    which are only there because a dispatch table slot keeps their place: no
    header declares them either.
    """
    files = []
    for item in items:
        if not isinstance(item, dict) or set(item) != {"import"}:
            raise SpecError(f"{origin}: the top-level file only imports, got {item!r}")
        sub_path = base / item["import"]
        loaded = _load_yaml(sub_path)
        if not isinstance(loaded, dict):
            raise SpecError(f"{sub_path}: must hold one item (a mapping)")
        shared = loaded.pop("shared", False)
        compiler_abi = loaded.pop("compiler_abi", False)
        phased_out = loaded.pop("phased_out", False)
        for key, value in (
            ("shared", shared),
            ("compiler_abi", compiler_abi),
            ("phased_out", phased_out),
        ):
            if not isinstance(value, bool):
                raise SpecError(f"{sub_path}: '{key}' must be true or false")
        _check_no_imports([loaded], sub_path)
        files.append(
            {
                "path": sub_path,
                "shared": shared,
                "compiler_abi": compiler_abi,
                "phased_out": phased_out,
                "item": loaded,
            }
        )
    return files


def _check_no_imports(items: list, origin: Path) -> None:
    for item in items:
        if not isinstance(item, dict):
            raise SpecError(f"{origin}: item must be a mapping, got {item!r}")
        if "import" in item:
            raise SpecError(f"{origin}: only the top-level file imports")
        for key in ("then", "else", "items"):
            _check_no_imports(item.get(key) or [], origin)
        for br in item.get("elifs", []):
            _check_no_imports(br.get("then") or [], origin)


def validate_items(items: list, where: str) -> None:
    for item in items:
        kind = item_kind(item)
        name = item.get(kind)
        loc = f"{where}: {kind} {name!r}"
        extra = set(item) - ITEM_KINDS[kind] - {kind}
        if extra:
            raise SpecError(f"{loc}: unknown keys {sorted(extra)}")
        enumerators = item.get("enumerators")
        if not isinstance(enumerators, dict):
            enumerators = {}
        for entity in [item, *_all_fields(item.get("fields"))] + [
            e for e in enumerators.values() if isinstance(e, dict)
        ]:
            _validate_deprecated(entity, loc)
            _validate_docs(entity, loc)
            _validate_deprecation_docs(entity, loc)
        if kind == "function":
            _validate_params(item.get("params"), loc)
            pts = item.get("per_thread_stream")
            if "per_thread_stream" in item and (
                "body" in item
                or not (
                    pts is True or (isinstance(pts, dict) and set(pts) <= {"export"})
                )
            ):
                raise SpecError(
                    f"{loc}: per_thread_stream must be true or {{export: <version>}}, on "
                    "a function that is not inline"
                )
        if "size" in item and not re.fullmatch(r"[1-9][0-9]*", str(item["size"])):
            raise SpecError(f"{loc}: size must be a number of bytes")
        if kind in ("enum", "struct", "union"):
            if not isinstance(name, str):
                raise SpecError(f"{loc}: a {kind} needs a name")
            if "public_name" in item and (
                item["public_name"] == name or item.get("c_typedef") is False
            ):
                raise SpecError(
                    f"{loc}: 'public_name' is the typedef name, when it differs from the "
                    f"{kind} name"
                )
        if kind == "enum":
            enumerators = item.get("enumerators")
            if not isinstance(enumerators, dict):
                raise SpecError(
                    f"{loc}: enumerators must be a mapping name -> {{value, doc}}"
                )
            for ename, body in enumerators.items():
                if body is not None and (
                    not isinstance(body, dict) or set(body) - ENUMERATOR_KEYS
                ):
                    raise SpecError(f"{loc}: bad enumerator {ename}: {body!r}")
        if "constructor" in item:
            ctor = item["constructor"]
            bad = set(ctor) - CONSTRUCTOR_KEYS
            if bad:
                raise SpecError(f"{loc}: unknown constructor keys {sorted(bad)}")
            _validate_params(ctor.get("params"), f"{loc} constructor")
        if kind in ("struct", "union"):
            _validate_fields(item.get("fields"), loc)
        for key in ("then", "else", "items"):
            if key in item:
                validate_items(item[key], where)
        for br in item.get("elifs", []):
            validate_items(br["then"], where)


def _validate_docs(entity: dict, loc: str) -> None:
    """`doc` is the brief (a string); `doxygen` holds other doxygen commands."""
    if "doc" in entity and not isinstance(entity["doc"], str):
        raise SpecError(f"{loc}: 'doc' must be a string (use 'doxygen' for more)")
    dox = entity.get("doxygen")
    if dox is None:
        return
    if not isinstance(dox, dict) or not dox:
        raise SpecError(f"{loc}: 'doxygen' must be a non-empty mapping")
    bad = set(dox) - set(DOXYGEN_KEYS)
    if bad:
        raise SpecError(f"{loc}: unknown doxygen commands {sorted(bad)}")
    if "brief" in dox and "doc" in entity:
        raise SpecError(f"{loc}: both 'doc' and 'doxygen.brief' given")
    for key, value in dox.items():
        if key == "returns" and isinstance(value, list):
            _validate_error_list(value, loc)
            continue
        ok = isinstance(value, str) or (
            key in REPEATABLE_KEYS
            and isinstance(value, list)
            and all(isinstance(v, str) for v in value)
        )
        if not ok:
            raise SpecError(f"{loc}: bad value for doxygen '{key}': {value!r}")
        if key == "ingroup":
            for group in value if isinstance(value, list) else [value]:
                if not re.fullmatch(r"\w+", group):
                    raise SpecError(f"{loc}: 'ingroup' is a group name: {group!r}")


def _validate_error_list(entries: list, loc: str) -> None:
    """`returns` as a list: error code names, or `{code, when}` mappings."""
    if not entries:
        raise SpecError(f"{loc}: 'returns' list is empty")
    for e in entries:
        ok = (isinstance(e, str) and re.fullmatch(r"\w+", e)) or (
            isinstance(e, dict)
            and set(e) <= {"code", "when"}
            and isinstance(e.get("code"), str)
            and isinstance(e.get("when", ""), str)
        )
        if not ok:
            raise SpecError(
                f"{loc}: bad 'returns' entry {e!r} (a code or {{code, when}})"
            )
    codes = [e if isinstance(e, str) else e["code"] for e in entries]
    dups = sorted({c for c in codes if codes.count(c) > 1})
    if dups:
        raise SpecError(f"{loc}: error codes listed twice: {dups}")


def check_error_codes(items: list, where: str) -> None:
    """Checks that functions only return error codes their return type defines.

    Applies to `returns` lists and to `#code` references in `returns` text of
    functions returning an enum of the spec (e.g. hipError_t).
    """
    enums = {
        type_name(it): set(it.get("enumerators") or {})
        for it, _ in iter_items(items)
        if "enum" in it
    }
    for it, _ in iter_items(items):
        returns = (it.get("doxygen") or {}).get("returns") if "function" in it else None
        if returns is None:
            continue
        rtype = it.get("return_type", "hipError_t")
        loc = f"{where}: function {it['function']!r}"
        if isinstance(returns, list):
            if rtype not in enums:
                raise SpecError(
                    f"{loc}: lists error codes, but returns {rtype}, not an enum"
                )
            codes = [e if isinstance(e, str) else e["code"] for e in returns]
        else:
            if rtype not in enums:
                continue
            # Prose may reference other symbols; check what looks like a code.
            codes = re.findall(r"#(hip(?:Success|Error\w+))\b", returns)
        unknown = [c for c in codes if c not in enums[rtype]]
        if unknown:
            raise SpecError(f"{loc}: {unknown} are not {rtype} values")


def check_no_overloads(items: list, where: str) -> None:
    """Checks that no function overloads another: the API is a C API.

    A function overloads an earlier one when it re-declares its name with
    different parameter types under compatible conditions. Versioned
    alternatives in mutually exclusive `#if` branches are not overloads. C++
    overloads (and templates) are header conveniences, not part of the spec.
    """
    seen: dict[str, list[tuple[tuple, list[str]]]] = {}
    for item, conds in iter_items(items):
        if "function" not in item:
            continue
        types = [p["type"] for p in (item.get("params") or {}).values()]
        for prev_conds, prev_types in seen.get(item["function"], []):
            compatible = conds[: len(prev_conds)] == prev_conds or (
                prev_conds[: len(conds)] == conds
            )
            if compatible and types != prev_types:
                raise SpecError(
                    f"{where}: function {item['function']!r} overloads an earlier "
                    "declaration; C++ overloads are not part of the spec"
                )
        seen.setdefault(item["function"], []).append((conds, types))


def _doc_texts(entity: dict) -> list[str]:
    texts = [entity["doc"]] if isinstance(entity.get("doc"), str) else []
    for value in (entity.get("doxygen") or {}).values():
        texts += [
            v
            for v in (value if isinstance(value, list) else [value])
            if isinstance(v, str)
        ]
    return texts


def _validate_deprecation_docs(entity: dict, loc: str) -> None:
    """Deprecation is `deprecated`; the generator documents it."""
    if any(re.search(r"[@\\]deprecated\b", t) for t in _doc_texts(entity)):
        raise SpecError(f"{loc}: '@deprecated' in a doc: use the 'deprecated' key")
    warnings = (entity.get("doxygen") or {}).get("warning", [])
    warnings = warnings if isinstance(warnings, list) else [warnings]
    if entity.get("deprecated") and any(
        isinstance(w, str) and re.search(r"deprecated", w, re.I) for w in warnings
    ):
        raise SpecError(
            f"{loc}: a warning that it is deprecated: the generator adds it from 'deprecated'"
        )


def _validate_deprecated(entity: dict, loc: str) -> None:
    """`deprecated` is `true` or a message explaining what to use instead."""
    value = entity.get("deprecated")
    if value is None:
        return
    if value is not True and not (isinstance(value, str) and value):
        raise SpecError(f"{loc}: 'deprecated' must be true or a message, got {value!r}")


def _validate_params(params, loc: str) -> None:
    """`params` maps parameter names, in order, to {type, dir, default, doc, ...}."""
    if params is None:
        return
    if not isinstance(params, dict):
        raise SpecError(f"{loc}: 'params' must be a mapping name -> {{type, ...}}")
    for name, p in params.items():
        if not re.fullmatch(r"[A-Za-z_]\w*", str(name)):
            raise SpecError(f"{loc}: bad parameter name {name!r}")
        if not isinstance(p, dict) or set(p) - PARAM_KEYS or "type" not in p:
            raise SpecError(f"{loc}: bad parameter {name}: {p!r}")
        if p.get("dir") not in (None, "in", "out", "inout"):
            raise SpecError(f"{loc}: bad direction of parameter {name}: {p['dir']!r}")
        if "doc" in p and not isinstance(p["doc"], str):
            raise SpecError(f"{loc}: doc of parameter {name} must be a string")


def _validate_fields(fields, loc: str) -> None:
    """`fields` maps field names, in order, to {type, ...} or a nested aggregate.

    A named nested aggregate has `struct` or `union`: its own fields, or the
    name of its type with its `fields` next to it. An anonymous one is keyed by
    its keyword and maps directly to its fields: `union: {a: {type: int}, ...}`.
    When a struct has several anonymous members, or unnamed bit-fields, each is
    keyed by a name of its own, which C does not see, and has `anonymous: true`.
    """
    if fields is None:
        return
    if not isinstance(fields, dict):
        raise SpecError(f"{loc}: 'fields' must be a mapping name -> {{type, ...}}")
    for name, f in fields.items():
        if name in ("struct", "union"):
            _validate_fields(f, f"{loc}.<anonymous {name}>")
            continue
        if not re.fullmatch(r"[A-Za-z_]\w*", str(name)):
            raise SpecError(f"{loc}: bad field name {name!r}")
        if not isinstance(f, dict):
            raise SpecError(f"{loc}: bad field {name}: {f!r}")
        nested = [k for k in ("struct", "union") if k in f]
        if nested:
            if len(nested) > 1 or set(f) - NESTED_FIELD_KEYS:
                raise SpecError(f"{loc}: bad nested field {name}: {sorted(f)}")
            if isinstance(f[nested[0]], str) != ("fields" in f):
                raise SpecError(
                    f"{loc}: nested field {name}: `{nested[0]}` is the name of the type, "
                    "with `fields`, or its fields"
                )
            _validate_fields(nested_fields(f)[1], f"{loc}.{name}")
        elif set(f) - FIELD_KEYS or "type" not in f:
            raise SpecError(f"{loc}: bad field {name}: {f!r}")
        if "doc" in f and not isinstance(f["doc"], str):
            raise SpecError(f"{loc}: doc of field {name} must be a string")
        if "anonymous" in f and (
            f["anonymous"] is not True
            or (not nested and "bits" not in f)
            or (nested and "fields" in f)
        ):
            raise SpecError(
                f"{loc}: anonymous is `true`, for an unnamed bit-field or a member of "
                f"an unnamed struct or union type: {name}"
            )


def type_name(item: dict) -> str:
    """The name code uses for an enum/struct/union: its typedef name, if any."""
    return item.get("public_name") or item[item_kind(item)]


def nested_fields(field: dict) -> tuple[str | None, dict]:
    """(type name or None, fields) of a nested aggregate field."""
    kind = "struct" if "struct" in field else "union"
    if isinstance(field[kind], str):
        return field[kind], field.get("fields") or {}
    return None, field[kind] or {}


def _all_fields(fields) -> list[dict]:
    """All named field bodies, including those of nested aggregates."""
    out = []
    for name, f in (fields or {}).items() if isinstance(fields, dict) else []:
        if name in ("struct", "union"):
            out += _all_fields(f)
        elif isinstance(f, dict):
            out.append(f)
            if any(k in f for k in ("struct", "union")):
                out += _all_fields(nested_fields(f)[1])
    return out


def fields_of(entity: dict) -> list[dict]:
    """The fields of a struct/union in order, with their names.

    Nested aggregates have `struct`/`union` set to their own fields_of() list
    and `type_name` to the name of their type, if any; anonymous members
    (the bare `struct`/`union` keys, or `anonymous: true`: unnamed bit-fields
    and aggregates, keyed by a name the spec only uses to tell them apart)
    have name None.
    """
    out = []
    for name, f in (entity.get("fields") or {}).items():
        if name in ("struct", "union"):
            out.append({"name": None, name: fields_of({"fields": f})})
            continue
        f = dict(f)
        for k in ("struct", "union"):
            if k in f:
                type_name, nested = nested_fields(f)
                f.pop("fields", None)
                f[k] = fields_of({"fields": nested})
                if type_name:
                    f["type_name"] = type_name
        out.append({**f, "name": None if f.pop("anonymous", False) else name})
    return out


def params_of(entity: dict) -> list[dict]:
    """The parameters of a function (or constructor) in order, with their names.

    Returns dicts `{"name": ..., "type": ..., ...}`; empty if there are none.
    """
    return [{"name": name, **p} for name, p in (entity.get("params") or {}).items()]


def iter_items(items: list, conditions: tuple = ()):
    """Yields (item, conditions) for every item, descending into groups/conditionals.

    `conditions` is the tuple of preprocessor conditions guarding the item,
    e.g. ("HIP_TARGET_API_VERSION >= 600",). Useful for generators that need
    the API list (tracing, dispatch tables, ...).
    """
    for item in items:
        kind = item_kind(item)
        yield item, conditions
        if kind in ("group", "section"):
            yield from iter_items(item["items"], conditions)
        elif kind in ("if", "ifdef", "ifndef"):
            if kind == "if":
                c = _paren(item["if"])
            elif kind == "ifdef":
                c = f"defined({item['ifdef']})"
            else:
                c = f"!defined({item['ifndef']})"
            yield from iter_items(item["then"], conditions + (c,))
            negated = [f"!{_paren(c)}"]
            for br in item.get("elifs", []):
                yield from iter_items(
                    br["then"], conditions + tuple(negated) + (_paren(br["elif"]),)
                )
                negated.append(f"!{_paren(br['elif'])}")
            if "else" in item:
                yield from iter_items(item["else"], conditions + tuple(negated))


def _paren(cond: str) -> str:
    """Parenthesizes a condition so it can be combined with && and !."""
    if re.fullmatch(r"!?\s*(defined\s*)?\(?\s*\w+\s*\)?", cond):
        return cond
    return f"({cond})"


# ----------------------------------------------------------------------------
# Writing (used by the importer)
# ----------------------------------------------------------------------------


class _Dumper(yaml.SafeDumper):
    pass


# Plain C integer literals that YAML also reads as integers (no suffixes).
_C_INT_RE = re.compile(r"-?(0[xX][0-9a-fA-F]+|[0-9]+)")


def _str_representer(dumper: yaml.SafeDumper, data: str):
    if (
        _C_INT_RE.fullmatch(data)
        and dumper.resolve(yaml.ScalarNode, data, (True, False))
        == "tag:yaml.org,2002:int"
    ):
        # Written unquoted; _Loader reads it back with the same spelling.
        return dumper.represent_scalar("tag:yaml.org,2002:int", data)
    if "\n" in data:
        return dumper.represent_scalar("tag:yaml.org,2002:str", data, style="|")
    return dumper.represent_scalar("tag:yaml.org,2002:str", data)


_Dumper.add_representer(str, _str_representer)


class _FlowList(list):
    """A list written in flow style: `[a, b]`."""


_Dumper.add_representer(
    _FlowList,
    lambda dumper, data: dumper.represent_sequence(
        "tag:yaml.org,2002:seq", data, flow_style=True
    ),
)
# `hipErrorTbd:` rather than `hipErrorTbd: null`.
_Dumper.add_representer(
    type(None), lambda dumper, _: dumper.represent_scalar("tag:yaml.org,2002:null", "")
)


_NOTE_KEY = "__notes__"
_NOTE_LINE_RE = re.compile(rf"^( *)(- )?{_NOTE_KEY}: (\d+)$")


def _clean(obj, notes: list[list[str]], keep_none: bool = False):
    """Drops None values; replaces `__notes__` with placeholders (see dump_yaml).

    None is kept in enumerator mappings, where it means "name only".
    """
    if isinstance(obj, dict):
        out = {}
        if obj.get(_NOTE_KEY):
            notes.append(obj[_NOTE_KEY])
            out[_NOTE_KEY] = len(notes) - 1
        for k, v in obj.items():
            if (v is not None or keep_none) and k != _NOTE_KEY:
                is_enum_map = k == "enumerators"
                out[k] = _clean(v, notes, keep_none=is_enum_map)
                if (
                    k == "returns"
                    and isinstance(v, list)
                    and all(isinstance(e, str) for e in v)
                ):
                    # Error codes alone: `returns: [hipSuccess, hipErrorInvalidValue]`.
                    out[k] = _FlowList(out[k])
        return out
    if isinstance(obj, list):
        return [_clean(v, notes) for v in obj]
    if isinstance(obj, str):
        return "\n".join(l.rstrip() for l in obj.split("\n"))
    return obj


YAML_WIDTH = 100
_FLOW_LIST_RE = re.compile(r"^( *)(- )?(\w+): \[(.*)\]$")


def flow_list_lines(indent: str, key: str, values: list[str]) -> list[str]:
    """`key: [a, b, ...]` at `indent`, filled up to YAML_WIDTH columns; continuation
    lines are indented under the key.
    """
    lines = [f"{indent}{key}: ["]
    for i, v in enumerate(values):
        word = v + ("]" if i == len(values) - 1 else ",")
        if i and len(lines[-1]) + 1 + len(word) > YAML_WIDTH:
            lines.append(indent + "  " + word)
        else:
            lines[-1] += ("" if lines[-1].endswith("[") else " ") + word
    return lines


def _rewrap_flow_lists(text: str) -> str:
    """Re-fills the flow lists that PyYAML wrapped past the width."""
    lines = text.split("\n")
    out: list[str] = []
    i = 0
    while i < len(lines):
        line = lines[i]
        j = i
        if re.match(r"^ *(- )?\w+: \[", line):
            while not lines[j].endswith("]"):
                j += 1
            joined = line + "".join(" " + l.strip() for l in lines[i + 1 : j + 1])
            m = _FLOW_LIST_RE.match(joined)
            indent = m.group(1) + ("  " if m.group(2) else "")
            values = [v.strip() for v in m.group(4).split(",")]
            new = flow_list_lines(indent, m.group(3), values)
            if m.group(2):
                new[0] = m.group(1) + "- " + new[0][len(indent) :]
            out += new
        else:
            out.append(line)
        i = j + 1
    return "\n".join(out)


def dump_yaml(data) -> str:
    """Dumps spec data; `__notes__` lists become YAML comments above their item.

    Notes are developer comments about the spec. They are not part of the API,
    so they are YAML comments rather than data.
    """
    notes: list[list[str]] = []
    text = yaml.dump(
        _clean(data, notes),
        Dumper=_Dumper,
        sort_keys=False,
        width=100,
        allow_unicode=True,
        default_flow_style=False,
        indent=2,
    )
    lines = text.split("\n")
    out: list[str] = []
    for i, line in enumerate(lines):
        m = _NOTE_LINE_RE.match(line)
        if not m:
            out.append(line)
            continue
        indent, dash, idx = m.group(1), m.group(2), int(m.group(3))
        comments = [
            f"{indent}# {l}".rstrip() for n in notes[idx] for l in n.split("\n")
        ]
        if dash:
            # The placeholder was the first key of a list item: the next key
            # becomes the first one.
            out += comments
            nxt = lines[i + 1]
            assert nxt.startswith(indent + "  "), nxt
            lines[i + 1] = indent + "- " + nxt[len(indent) + 2 :]
        elif not indent:
            out += comments  # top-level mapping of a file
        else:
            # The placeholder is the first key of a mapping that is the value
            # of a key (e.g. an enumerator): put the comments above that key.
            # If notes were the only content, the key now maps to null.
            parent = out.pop()
            parent_indent = len(parent) - len(parent.lstrip())
            assert parent.endswith(":") and parent_indent == len(indent) - 2, parent
            out += [c[2:] for c in comments] + [parent]
    return _rewrap_flow_lists("\n".join(out))
