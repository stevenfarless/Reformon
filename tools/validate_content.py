#!/usr/bin/env python3
"""Validate Reformon content: debate data, dialogue and chapter references.

Reads the C tables in overlay/src/reformon/wittenberg.c, the chapter maps
under overlay/data/maps/ and the source list in docs/HISTORICAL_SOURCES.md.
Needs only the Python standard library (no compiler, ROM or network).

Rules checked (docs/GAME_DESIGN.md sections 4 and 7,
docs/COURSE_CORRECTIONS.md section 3, docs/HISTORICAL_SOURCES.md,
docs/TECHNICAL_ARCHITECTURE.md section 6.4):

- Stable IDs are unique across arguments, counters and evidence records.
- Every argument, counter and evidence record has a valid source class and a
  citation that starts with a citation key listed in HISTORICAL_SOURCES.md
  and gives a section or page reference.
- Evidence metadata is complete and valid; each record supports at least one
  argument category the player uses, and when a counter can challenge evidence
  at least one evidence record is contested.
- Every argument is answered by at least one counter of the other side, or is
  listed in INTENTIONAL_COUNTER_GAPS with a reason.
- Audience groups have unique ids and short clean names, and their like and
  dislike masks are valid, non-empty and do not overlap.
- On-screen dialogue and spoken debate text carry no source tags, citation
  keys, bracketed stage directions or banned anachronistic terms.
- Pre-wrapped message-box text has at most MAX_LINES_PER_PAGE lines of at
  most MAX_LINE_CHARS characters per page.
- Map objects, music, scripts, text labels and entry points exist.

Usage: python3 tools/validate_content.py [--root PATH]
"""

import argparse
import json
import re
import sys
from pathlib import Path

# Message box rules used by the project: the FireRed box shows two lines of
# pre-wrapped text per page. Longer lines scroll or clip.
MAX_LINE_CHARS = 36
MAX_LINES_PER_PAGE = 2
MAX_ARG_NAME_CHARS = 12
MAX_AUDIENCE_NAME_CHARS = 12

# Words that do not belong in 1517-1521 speech. See
# docs/THEOLOGICAL_REVIEW.md section 3 ("Words and labels").
BANNED_TERMS = {
    "Protestant": "term from the 1529 Protestation at Speyer",
    "Protestantism": "term from the 1529 Protestation at Speyer",
    "Lutheran": "polemical party label that develops later in the controversy",
    "Lutheranism": "polemical party label that develops later in the controversy",
    "Counter-Reformation": "19th-century term",
    "Calvinism": "later reform; Calvin was a child in 1517",
    "Calvinist": "later reform; Calvin was a child in 1517",
    "Puritan": "later movement",
    "Pietism": "17th-century movement",
}
_BANNED_BY_CASEFOLD = {key.casefold(): (key, why) for key, why in BANNED_TERMS.items()}
BANNED_RE = re.compile(
    r"\b(" + "|".join(sorted(BANNED_TERMS, key=len, reverse=True)) + r")\b",
    re.IGNORECASE,
)

# Arguments that intentionally have no counter from the other side. Key is
# the stable argument id; value says why the gap is deliberate.
INTENTIONAL_COUNTER_GAPS = {}

SOURCE_TAG_RE = re.compile(r"\((?:DOC|REPORTED|FICT|LEGEND)\)")
KEY_RE = re.compile(r"\(([A-Z][A-Z0-9]*(?:-[A-Z0-9]+)*)\)")
CIT_START_RE = re.compile(r"^\(([A-Z][A-Z0-9]*(?:-[A-Z0-9]+)*)\)")
C_LITERAL_RE = re.compile(r'"((?:[^"\\]|\\.)*)"')
STRING_CONST_RE = re.compile(
    r'static\s+const\s+u8\s+(\w+)\[\]\s*=\s*_\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)\)\s*;',
    re.S,
)
ENUM_RE = re.compile(r"enum\s*\{(.*?)\}\s*;", re.S)
SOURCE_KEY_RE = re.compile(r"^\|\s*`([A-Z][A-Z0-9]*(?:-[A-Z0-9]+)*)`\s*\|", re.M)
DEFINE_INT_RE = re.compile(r"^#define\s+(RF_\w+)\s+(\d+)\s*$", re.M)

MAP_PAGE_BREAK = "\f"


class ParseError(Exception):
    """A source file does not have the shape the validator understands."""


def strip_c_comments(text):
    """Remove C comments while leaving string and character literals intact."""
    out = []
    i = 0
    n = len(text)
    while i < n:
        c = text[i]
        if c in ('"', "'"):
            j = i + 1
            while j < n:
                if text[j] == "\\":
                    j += 2
                    continue
                if text[j] == c:
                    j += 1
                    break
                j += 1
            out.append(text[i:j])
            i = j
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            out.append(" ")
        elif text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
        else:
            out.append(c)
            i += 1
    return "".join(out)


def decode_c_escapes(value):
    """Decode the escapes used in the project's C string literals."""
    out = []
    i = 0
    while i < len(value):
        c = value[i]
        if c == "\\" and i + 1 < len(value):
            nxt = value[i + 1]
            out.append({"n": "\n", "r": "\r", "t": "\t", "0": "\0"}.get(nxt, nxt))
            i += 2
        else:
            out.append(c)
            i += 1
    return "".join(out)


def decode_map_string(value):
    """Decode a .string literal from a map text file.

    \\n, \\l and \\v are line breaks; \\p is a page break (returned as a form
    feed). The '$' terminator is kept so callers can check for it.
    """
    out = []
    i = 0
    while i < len(value):
        c = value[i]
        if c == "\\" and i + 1 < len(value):
            nxt = value[i + 1]
            if nxt == "p":
                out.append(MAP_PAGE_BREAK)
            elif nxt in ("n", "l", "v"):
                out.append("\n")
            else:
                out.append(nxt)
            i += 2
        else:
            out.append(c)
            i += 1
    return "".join(out)


def find_matching(text, start, open_ch="{", close_ch="}"):
    """Return the index of the bracket that closes text[start]."""
    depth = 0
    i = start
    quote = None
    while i < len(text):
        c = text[i]
        if quote is not None:
            if c == "\\":
                i += 2
                continue
            if c == quote:
                quote = None
        elif c in ('"', "'"):
            quote = c
        elif c == open_ch:
            depth += 1
        elif c == close_ch:
            depth -= 1
            if depth == 0:
                return i
        i += 1
    raise ParseError("unbalanced brackets")


def split_top_level(text, sep=","):
    """Split on `sep` outside strings, parentheses, brackets and braces."""
    parts = []
    start = 0
    depth = 0
    quote = None
    i = 0
    while i < len(text):
        c = text[i]
        if quote is not None:
            if c == "\\":
                i += 2
                continue
            if c == quote:
                quote = None
        elif c in ('"', "'"):
            quote = c
        elif c in "([{":
            depth += 1
        elif c in ")]}":
            depth -= 1
        elif c == sep and depth == 0:
            parts.append(text[start:i])
            start = i + 1
        i += 1
    parts.append(text[start:])
    return parts


def parse_enums(header_text):
    """Map every enum constant in the header to its integer value."""
    env = {}
    for block in ENUM_RE.findall(strip_c_comments(header_text)):
        next_value = 0
        for item in block.split(","):
            item = item.strip()
            if not item:
                continue
            if "=" in item:
                name, value = item.split("=", 1)
                name = name.strip()
                value = value.strip()
                try:
                    next_value = int(value, 0)
                except ValueError as exc:
                    raise ParseError(f"cannot read enum value {name} = {value}") from exc
            else:
                name = item
            env[name] = next_value
            next_value += 1
    return env


def parse_struct_fields(header_text, struct_name):
    """Return [(field_name, kind), ...] in declaration order.

    kind is "str" for char pointers and table pointers, "def" for an
    RfSideDef sub-struct and "int" for integer fields.
    """
    pattern = re.compile(
        r"typedef\s+struct\s*\{([^{}]*)\}\s*" + re.escape(struct_name) + r"\s*;",
        re.S,
    )
    match = pattern.search(strip_c_comments(header_text))
    if not match:
        raise ParseError(f"struct {struct_name} not found in debate.h")
    fields = []
    for decl in match.group(1).split(";"):
        decl = " ".join(decl.split())
        if not decl:
            continue
        field = re.match(
            r"^(?P<type>[A-Za-z_][A-Za-z0-9_\s]*?)\s*(?P<star>\*+)?\s*"
            r"(?P<name>[A-Za-z_][A-Za-z0-9_]*)$",
            decl,
        )
        if not field:
            raise ParseError(f"cannot read field declaration {decl!r}")
        if field.group("star"):
            kind = "str"
        elif field.group("type").strip() == "RfSideDef":
            kind = "def"
        else:
            kind = "int"
        fields.append((field.group("name"), kind))
    return fields


def eval_int(expr, env):
    """Evaluate a small constant expression from the data tables."""
    expr = expr.strip()
    expr = re.sub(r"RF_CAT_BIT\s*\(\s*([^()]+)\s*\)", r"(1 << (\1))", expr)

    def replace_name(match):
        name = match.group(0)
        if name in env:
            return str(env[name])
        raise ParseError(f"unknown identifier {name!r} in {expr!r}")

    expr = re.sub(r"\b[A-Za-z_]\w*\b", replace_name, expr)
    expr = re.sub(r"(?<=\d)[uU]\b", "", expr)
    if not re.fullmatch(r"[0-9\s|&()<>+\-*/~^%]*", expr):
        raise ParseError(f"unsupported expression {expr!r}")
    return int(eval(expr, {"__builtins__": {}}, {}))  # noqa: S307 - restricted syntax


def parse_string_constants(source_text):
    """Map `static const u8 sName[] = _("...");` constants to decoded text."""
    constants = {}
    for match in STRING_CONST_RE.finditer(source_text):
        name = match.group(1)
        literals = C_LITERAL_RE.findall(match.group(2))
        constants[name] = "".join(decode_c_escapes(lit) for lit in literals)
    return constants


def resolve_field(expr, kind, strings, env):
    expr = expr.strip()
    if kind == "str":
        ref = re.match(r"^\(\s*const\s+char\s*\*\s*\)\s*([A-Za-z_]\w*)$", expr)
        if ref:
            name = ref.group(1)
            if name not in strings:
                raise ParseError(f"unknown string constant {name}")
            return strings[name]
        if expr in ("0", "NULL"):
            return None
        if re.fullmatch(r'(?:\s*"(?:[^"\\]|\\.)*")+\s*', expr):
            return "".join(decode_c_escapes(lit) for lit in C_LITERAL_RE.findall(expr))
        if re.fullmatch(r"[A-Za-z_]\w*", expr):
            return expr
        raise ParseError(f"cannot read string field {expr!r}")
    if kind == "def":
        inner = expr.strip()
        if not inner.startswith("{") or not inner.endswith("}"):
            raise ParseError(f"cannot read side definition {expr!r}")
        values = [part.strip() for part in split_top_level(inner[1:-1])]
        if len(values) != 3:
            raise ParseError("side definition must have 3 numbers")
        return {
            "credibility": eval_int(values[0], env),
            "composure": eval_int(values[1], env),
            "defence": eval_int(values[2], env),
        }
    return eval_int(expr, env)


def parse_table(source_text, struct_type, table_name, field_specs, env, strings):
    """Parse one constant table of structs into a list of field dicts."""
    clean = strip_c_comments(source_text)
    pattern = re.compile(
        r"static\s+const\s+" + re.escape(struct_type) + r"\s+"
        + re.escape(table_name) + r"\[[^\]]*\]\s*=\s*\{"
    )
    match = pattern.search(clean)
    if not match:
        raise ParseError(f"table {table_name} not found")
    open_index = match.end() - 1
    close_index = find_matching(clean, open_index)
    body = clean[open_index + 1:close_index]
    rows = []
    i = 0
    while i < len(body):
        c = body[i]
        if c == "{":
            end = find_matching(body, i)
            values = [part.strip() for part in split_top_level(body[i + 1:end])]
            if len(values) != len(field_specs):
                raise ParseError(
                    f"{table_name} entry has {len(values)} fields, "
                    f"expected {len(field_specs)}"
                )
            row = {}
            for (name, kind), expr in zip(field_specs, values):
                row[name] = resolve_field(expr, kind, strings, env)
            rows.append(row)
            i = end + 1
        elif c.isspace() or c == ",":
            i += 1
        else:
            raise ParseError(f"unexpected text in table {table_name}: {body[i:i + 20]!r}")
    return rows


def parse_config(source_text, field_specs, tables, env):
    """Parse `const RfDebateConfig gReformonWittenbergDebate = {...};`."""
    clean = strip_c_comments(source_text)
    match = re.search(r"\bgReformonWittenbergDebate\s*=\s*\{", clean)
    if not match:
        raise ParseError("gReformonWittenbergDebate not found")
    open_index = match.end() - 1
    close_index = find_matching(clean, open_index)
    parts = [part.strip() for part in split_top_level(clean[open_index + 1:close_index])]
    if len(parts) != len(field_specs):
        raise ParseError(
            "gReformonWittenbergDebate has "
            f"{len(parts)} fields, expected {len(field_specs)}"
        )
    config = {}
    for (name, kind), expr in zip(field_specs, parts):
        if kind == "str":
            config[name] = expr
        elif kind == "def":
            config[name] = resolve_field(expr, "def", {}, env)
        else:
            count = re.fullmatch(r"ARRAY_COUNT\s*\(\s*(\w+)\s*\)", expr)
            if count:
                config[name] = len(tables.get(count.group(1), []))
            else:
                config[name] = eval_int(expr, env)
    return config


def parse_source_keys(source_text):
    return [match.group(1) for match in SOURCE_KEY_RE.finditer(source_text)]


def canonical_banned_term(word):
    return _BANNED_BY_CASEFOLD.get(word.casefold()) or (word, BANNED_TERMS.get(word, ""))


def clean_speech_errors(text, where):
    """Rules for text a player can read: no tags, keys, brackets or modern terms."""
    errors = []
    if text is None:
        return errors
    tag = SOURCE_TAG_RE.search(text)
    if tag:
        errors.append(f"{where}: source tag {tag.group(0)} appears on screen")
    else:
        key = KEY_RE.search(text)
        if key:
            errors.append(f"{where}: citation key {key.group(0)} appears on screen")
    if "[" in text or "]" in text:
        errors.append(f"{where}: bracketed stage direction found in on-screen text")
    term = BANNED_RE.search(text)
    if term:
        word, reason = canonical_banned_term(term.group(0))
        errors.append(f"{where}: banned anachronistic term {word!r} ({reason})")
    return errors


def box_errors(text, where, max_lines=MAX_LINES_PER_PAGE):
    """Check a pre-wrapped text against the project's message box rules."""
    errors = []
    if not text:
        return errors
    lines = text.split("\n")
    if len(lines) > max_lines:
        errors.append(
            f"{where}: {len(lines)} lines (the box shows {max_lines} lines per page)"
        )
    for line in lines:
        if len(line) > MAX_LINE_CHARS:
            errors.append(
                f"{where}: line is {len(line)} characters (max {MAX_LINE_CHARS}): {line!r}"
            )
    return errors


def citation_errors(citation, keys, where):
    errors = []
    if not citation:
        return [f"{where}: missing citation"]
    match = CIT_START_RE.match(citation)
    if not match:
        return [
            f"{where}: citation must start with a (KEY) reference from HISTORICAL_SOURCES.md"
        ]
    for key in KEY_RE.findall(citation):
        if key not in keys:
            errors.append(f"{where}: citation key ({key}) is not in docs/HISTORICAL_SOURCES.md")
    if not re.search(r"\d", citation[match.end():]):
        errors.append(
            f"{where}: citation needs a section or page reference after ({match.group(1)})"
        )
    return errors


def non_empty(value):
    return isinstance(value, str) and value.strip() != ""


def parse_map_text(text):
    """Parse a map text.inc file into {label: decoded string}."""
    labels = {}
    current = None
    for raw in text.splitlines():
        line = raw.strip()
        if not line or line.startswith("@"):
            continue
        label = re.match(r"^([A-Za-z_]\w*):\s*$", line)
        if label:
            current = label.group(1)
            labels[current] = []
            continue
        string = re.match(r"^\.string\s+(.*)$", line)
        if string:
            if current is None:
                raise ParseError(f".string outside a label: {line!r}")
            for literal in C_LITERAL_RE.findall(string.group(1)):
                labels[current].append(decode_map_string(literal))
    return {name: "".join(chunks) for name, chunks in labels.items()}


def map_dialogue_errors(label, text, where):
    errors = []
    if not text.endswith("$"):
        errors.append(f"{where}: text must end with '$'")
    body = text[:-1] if text.endswith("$") else text
    if not body:
        errors.append(f"{where}: empty text")
        return errors
    errors.extend(clean_speech_errors(body, where))
    pages = body.split(MAP_PAGE_BREAK)
    for page_index, page in enumerate(pages, start=1):
        lines = page.split("\n")
        page_where = f"{where} page {page_index}"
        if len(lines) > MAX_LINES_PER_PAGE:
            errors.append(
                f"{page_where}: {len(lines)} lines (the box shows "
                f"{MAX_LINES_PER_PAGE} lines per page)"
            )
        for line in lines:
            if not line.strip():
                errors.append(f"{page_where}: empty line")
            elif line != line.strip():
                errors.append(f"{page_where}: line has leading or trailing spaces")
            if len(line) > MAX_LINE_CHARS:
                errors.append(
                    f"{page_where}: line is {len(line)} characters "
                    f"(max {MAX_LINE_CHARS}): {line!r}"
                )
    return errors


def add_citation(errors, row, source_keys, where):
    citation = row.get("citation")
    if not non_empty(citation):
        errors.append(f"{where}: missing citation")
        return
    errors.extend(citation_errors(citation, source_keys, where))


def validate_content(root):
    """Return (errors, stats) for the content under `root`."""
    root = Path(root)
    errors = []
    stats = {}

    def add(message):
        errors.append(message)

    debate_h_path = root / "overlay/include/reformon/debate.h"
    wittenberg_h_path = root / "overlay/include/reformon/wittenberg.h"
    wittenberg_c_path = root / "overlay/src/reformon/wittenberg.c"
    ui_c_path = root / "overlay/src/reformon/debate_ui.c"
    sources_path = root / "docs/HISTORICAL_SOURCES.md"

    for path in (debate_h_path, wittenberg_h_path, wittenberg_c_path, sources_path):
        if not path.is_file():
            return [f"missing required file: {path.relative_to(root)}"], stats

    header = debate_h_path.read_text(encoding="utf-8")
    chapter_header = wittenberg_h_path.read_text(encoding="utf-8")
    source = wittenberg_c_path.read_text(encoding="utf-8")
    clean_source = strip_c_comments(source)
    source_keys_list = parse_source_keys(sources_path.read_text(encoding="utf-8"))
    source_keys = set(source_keys_list)
    if not source_keys:
        add("docs/HISTORICAL_SOURCES.md: no citation keys found")
    for key in sorted(source_keys):
        if source_keys_list.count(key) > 1:
            add(f"docs/HISTORICAL_SOURCES.md: citation key {key} is listed more than once")

    try:
        enums = parse_enums(header)
        fields = {
            name: parse_struct_fields(header, name)
            for name in ("RfArgument", "RfCounter", "RfEvidence", "RfAudience", "RfDebateConfig")
        }
    except ParseError as exc:
        return [f"overlay/include/reformon/debate.h: {exc}"], stats
    defines = {name: int(value) for name, value in DEFINE_INT_RE.findall(chapter_header)}
    header_defines = {name: int(value) for name, value in DEFINE_INT_RE.findall(header)}
    env = dict(enums)
    env.update(header_defines)
    env.update(defines)
    strings = parse_string_constants(clean_source)

    try:
        player_args = parse_table(
            source, "RfArgument", "sPlayerArgs", fields["RfArgument"], env, strings
        )
        opp_args = parse_table(
            source, "RfArgument", "sOppArgs", fields["RfArgument"], env, strings
        )
        counters = parse_table(
            source, "RfCounter", "sCounters", fields["RfCounter"], env, strings
        )
        evidence = parse_table(
            source, "RfEvidence", "sEvidence", fields["RfEvidence"], env, strings
        )
        audience = parse_table(
            source, "RfAudience", "sAudience", fields["RfAudience"], env, strings
        )
        tables = {
            "sPlayerArgs": player_args,
            "sOppArgs": opp_args,
            "sCounters": counters,
            "sEvidence": evidence,
            "sAudience": audience,
        }
        config = parse_config(source, fields["RfDebateConfig"], tables, env)
    except ParseError as exc:
        return [f"overlay/src/reformon/wittenberg.c: {exc}"], stats

    stats.update(
        player_arguments=len(player_args),
        opponent_arguments=len(opp_args),
        counters=len(counters),
        evidence_records=len(evidence),
        audience_groups=len(audience),
    )

    # --- Stable ids ---------------------------------------------------------
    seen_ids = {}
    for kind, rows in (
        ("player argument", player_args),
        ("opponent argument", opp_args),
        ("counter", counters),
        ("evidence record", evidence),
        ("audience group", audience),
    ):
        for index, row in enumerate(rows):
            ident = row.get("id")
            where = f"{kind} {ident or f'#{index}'}"
            if not non_empty(ident):
                add(f"{where}: missing stable id")
                continue
            if ident in seen_ids:
                add(f"{where}: duplicate id {ident!r} (already used by {seen_ids[ident]})")
            else:
                seen_ids[ident] = kind

    # --- Arguments ----------------------------------------------------------
    cat_count = enums.get("RF_CAT_COUNT", 0)
    cat_mask = (1 << cat_count) - 1 if cat_count else 0
    for side_name, rows in (("Luther", player_args), ("Tetzel", opp_args)):
        for index, arg in enumerate(rows):
            where = f"argument {arg.get('id') or f'#{index}'} ({side_name})"
            for field in ("id", "name", "text"):
                if not non_empty(arg.get(field)):
                    add(f"{where}: missing {field}")
            category = arg.get("category")
            if not isinstance(category, int) or not 0 <= category < cat_count:
                add(f"{where}: invalid category {category!r}")
            if not 1 <= arg.get("strength", 0) <= 5:
                add(f"{where}: strength {arg.get('strength')!r} is outside 1..5")
            if not 1 <= arg.get("uses", 0) <= 3:
                add(f"{where}: uses {arg.get('uses')!r} is outside 1..3")
            if not 0 <= arg.get("risk", -1) <= enums.get("RF_RISK_HIGH", 2):
                add(f"{where}: invalid risk {arg.get('risk')!r}")
            if not 0 <= arg.get("source_type", -1) <= enums.get("RF_SRC_FICT", 3):
                add(f"{where}: invalid source class {arg.get('source_type')!r}")
            if not 0 <= arg.get("flavour", -1) <= enums.get("RF_FLAVOUR_PASTORAL", 3):
                add(f"{where}: invalid flavour {arg.get('flavour')!r}")
            for field in ("tags", "counters", "countered_by"):
                value = arg.get(field, 0)
                if not isinstance(value, int) or not 0 <= value <= 0xFFFF:
                    add(f"{where}: {field} {value!r} does not fit a 16-bit mask")
            for field in (
                "eff_self_cred", "eff_self_comp", "eff_self_mom",
                "eff_opp_cred", "eff_opp_comp", "eff_opp_mom",
            ):
                value = arg.get(field, 0)
                if not isinstance(value, int) or not -128 <= value <= 127:
                    add(f"{where}: {field} {value!r} does not fit a signed byte")
            add_citation(errors, arg, source_keys, where)
            speech = arg.get("name") or ""
            if "\n" in speech:
                add(f"{where}: battle name must be one line")
            if len(speech) > MAX_ARG_NAME_CHARS:
                add(
                    f"{where}: battle name is {len(speech)} characters "
                    f"(max {MAX_ARG_NAME_CHARS})"
                )
            errors.extend(clean_speech_errors(speech, f"{where} name"))
            errors.extend(clean_speech_errors(arg.get("text") or "", f"{where} text"))
            errors.extend(box_errors(arg.get("text") or "", f"{where} text"))

    # --- Counters -----------------------------------------------------------
    for index, counter in enumerate(counters):
        where = f"counter {counter.get('id') or f'#{index}'}"
        for field in ("id", "text"):
            if not non_empty(counter.get(field)):
                add(f"{where}: missing {field}")
        category = counter.get("category")
        if not isinstance(category, int) or not 0 <= category < cat_count:
            add(f"{where}: invalid category {category!r}")
        if not 1 <= counter.get("strength", 0) <= 5:
            add(f"{where}: strength {counter.get('strength')!r} is outside 1..5")
        if counter.get("challenges_evidence") not in (0, 1):
            add(f"{where}: challenges_evidence must be 0 or 1")
        if not 0 <= counter.get("source_type", -1) <= enums.get("RF_SRC_FICT", 3):
            add(f"{where}: invalid source class {counter.get('source_type')!r}")
        if counter.get("side") not in (
            enums.get("RF_SIDE_PLAYER"),
            enums.get("RF_SIDE_OPPONENT"),
        ):
            add(f"{where}: invalid side {counter.get('side')!r}")
        answers = counter.get("answers_categories", 0)
        if not isinstance(answers, int) or answers & ~cat_mask:
            add(f"{where}: answers_categories uses a bit outside RF_CAT_*")
        tags = counter.get("answers_tags", 0)
        if not isinstance(tags, int) or not 0 <= tags <= 0xFFFF:
            add(f"{where}: answers_tags {tags!r} does not fit a 16-bit mask")
        if answers == 0 and tags == 0:
            add(f"{where}: must answer at least one category or tag")
        add_citation(errors, counter, source_keys, where)
        errors.extend(clean_speech_errors(counter.get("text") or "", f"{where} text"))
        errors.extend(box_errors(counter.get("text") or "", f"{where} text"))

    # --- Audience groups ------------------------------------------------------
    for index, group in enumerate(audience):
        where = f"audience group {group.get('id') or f'#{index}'}"
        for field in ("id", "name"):
            if not non_empty(group.get(field)):
                add(f"{where}: missing {field}")
        name = group.get("name") or ""
        if len(name) > MAX_AUDIENCE_NAME_CHARS:
            add(
                f"{where}: name is {len(name)} characters "
                f"(max {MAX_AUDIENCE_NAME_CHARS})"
            )
        errors.extend(clean_speech_errors(name, f"{where} name"))
        likes = group.get("likes", 0)
        dislikes = group.get("dislikes", 0)
        for field, value in (("likes", likes), ("dislikes", dislikes)):
            if not isinstance(value, int) or value & ~cat_mask:
                add(f"{where}: {field} uses a bit outside RF_CAT_*")
        if isinstance(likes, int) and isinstance(dislikes, int):
            if (likes | dislikes) == 0:
                add(f"{where}: must like or dislike at least one category")
            if likes & dislikes:
                add(f"{where}: cannot both like and dislike the same category")

    # --- Evidence -----------------------------------------------------------
    evcat_count = enums.get("RF_EVCAT_HISTORICAL_RECORD", 5) + 1
    player_categories = {
        arg["category"] for arg in player_args if isinstance(arg.get("category"), int)
    }
    required_evidence_text = (
        "id", "title", "author", "date", "context",
        "reliability_note", "citation", "game_text", "availability",
    )
    for index, record in enumerate(evidence):
        where = f"evidence record {record.get('id') or f'#{index}'}"
        for field in required_evidence_text:
            if not non_empty(record.get(field)):
                add(f"{where}: missing {field}")
        category = record.get("category")
        if not isinstance(category, int) or not 0 <= category < evcat_count:
            add(f"{where}: invalid category {category!r}")
        if not 0 <= record.get("source_class", -1) <= enums.get("RF_SRC_CLASS_TERTIARY", 2):
            add(f"{where}: invalid source class {record.get('source_class')!r}")
        if not 0 <= record.get("evidence_type", -1) <= enums.get("RF_EV_TYPE_ARTIFACT", 2):
            add(f"{where}: invalid evidence type {record.get('evidence_type')!r}")
        if not 0 <= record.get("reliability", -1) <= enums.get("RF_RELIABILITY_WEAK", 2):
            add(f"{where}: invalid reliability {record.get('reliability')!r}")
        supports = record.get("supports_mask", 0)
        if not isinstance(supports, int) or supports == 0:
            add(f"{where}: supports_mask is empty")
        elif supports & ~cat_mask:
            add(f"{where}: supports_mask uses a bit outside RF_CAT_*")
        elif not any(supports & (1 << c) for c in player_categories):
            add(f"{where}: supports no argument category the player uses")
        if not 1 <= record.get("strength", 0) <= 5:
            add(f"{where}: strength {record.get('strength')!r} is outside 1..5")
        if not 1 <= record.get("uses", 0) <= 3:
            add(f"{where}: uses {record.get('uses')!r} is outside 1..3")
        countered = record.get("countered_by", 0)
        if not isinstance(countered, int) or not 0 <= countered <= 0xFFFF:
            add(f"{where}: countered_by {countered!r} does not fit a 16-bit mask")
        add_citation(errors, record, source_keys, where)
        errors.extend(clean_speech_errors(record.get("title") or "", f"{where} title"))
        errors.extend(clean_speech_errors(record.get("game_text") or "", f"{where} text"))

    # --- Counter coverage ---------------------------------------------------
    def covered(arg, defender_side):
        for counter in counters:
            if counter.get("side") != defender_side:
                continue
            if counter.get("answers_categories", 0) & (1 << arg["category"]):
                return True
            if counter.get("answers_tags", 0) & arg.get("tags", 0):
                return True
        return False

    uncovered = []
    checks = (
        (player_args, enums.get("RF_SIDE_OPPONENT"), "Tetzel"),
        (opp_args, enums.get("RF_SIDE_PLAYER"), "Luther"),
    )
    for rows, defender_side, defender_name in checks:
        for arg in rows:
            if covered(arg, defender_side):
                continue
            uncovered.append(arg["id"])
            if arg["id"] not in INTENTIONAL_COUNTER_GAPS:
                add(
                    f"argument {arg['id']}: no {defender_name} counter answers this "
                    "argument (add one, or list the gap in INTENTIONAL_COUNTER_GAPS "
                    "with a reason)"
                )
    for ident in INTENTIONAL_COUNTER_GAPS:
        if ident not in uncovered:
            add(
                f"INTENTIONAL_COUNTER_GAPS lists {ident}, but that argument has a "
                "counter (remove the stale gap entry)"
            )

    # --- Evidence challenge and contested records ---------------------------
    can_challenge = any(counter.get("challenges_evidence") == 1 for counter in counters)
    has_contested = any(
        record.get("reliability") == enums.get("RF_RELIABILITY_CONTESTED")
        for record in evidence
    )
    if can_challenge and not has_contested:
        add(
            "no evidence record is contested, but a counter can challenge "
            "evidence (add a contested record or remove the challenge)"
        )

    # --- Config consistency -------------------------------------------------
    for pointer_field, table_name, count_field in (
        ("player_args", "sPlayerArgs", "player_arg_count"),
        ("opp_args", "sOppArgs", "opp_arg_count"),
        ("counters", "sCounters", "counter_count"),
        ("evidence", "sEvidence", "evidence_count"),
        ("audience", "sAudience", "audience_count"),
    ):
        if config.get(pointer_field) != table_name:
            add(
                f"gReformonWittenbergDebate.{pointer_field} points at "
                f"{config.get(pointer_field)!r}, expected {table_name}"
            )
        if config.get(count_field) != len(tables[table_name]):
            add(
                f"gReformonWittenbergDebate.{count_field} is "
                f"{config.get(count_field)!r}, but {table_name} has "
                f"{len(tables[table_name])} entries"
            )
    evidence_count = len(evidence)
    collected = config.get("collected_evidence", 0)
    if not isinstance(collected, int) or collected & ~((1 << evidence_count) - 1):
        add(
            "gReformonWittenbergDebate.collected_evidence has a bit outside the "
            "evidence table"
        )
    elif collected != (1 << evidence_count) - 1:
        add(
            "gReformonWittenbergDebate.collected_evidence should start with every "
            "evidence record collected (all bits set)"
        )
    max_exchanges = config.get("max_exchanges", 0)
    if not 1 <= max_exchanges <= enums.get("RF_MAX_EXCHANGES", 20):
        add(
            f"gReformonWittenbergDebate.max_exchanges {max_exchanges!r} is outside "
            f"1..{enums.get('RF_MAX_EXCHANGES', 20)}"
        )
    audience_count = config.get("audience_count", 0)
    max_audience = header_defines.get("RF_MAX_AUDIENCE", 4)
    if not isinstance(audience_count, int) or not 0 <= audience_count <= max_audience:
        add(
            f"gReformonWittenbergDebate.audience_count {audience_count!r} is "
            f"outside 0..{max_audience}"
        )
    for field in ("player_def", "opp_def"):
        definition = config.get(field)
        if not isinstance(definition, dict):
            add(f"gReformonWittenbergDebate.{field} is not an RfSideDef")
            continue
        for stat, value in definition.items():
            high = 100 if stat in ("credibility", "composure") else 255
            if not isinstance(value, int) or not 0 <= value <= high:
                add(
                    f"gReformonWittenbergDebate.{field}.{stat} {value!r} is outside "
                    f"0..{high}"
                )

    ev_defines = {name: value for name, value in defines.items() if name.startswith("RF_EV_")}
    if sorted(ev_defines.values()) != list(range(evidence_count)):
        add(
            "wittenberg.h RF_EV_* bit indices must cover 0.."
            f"{evidence_count - 1} once each; found {sorted(ev_defines.values())}"
        )

    # --- UI strings ---------------------------------------------------------
    if ui_c_path.is_file():
        ui_text = strip_c_comments(ui_c_path.read_text(encoding="utf-8"))
        for match in STRING_CONST_RE.finditer(ui_text):
            name = match.group(1)
            text = "".join(
                decode_c_escapes(lit) for lit in C_LITERAL_RE.findall(match.group(2))
            )
            where = f"debate_ui.c {name}"
            errors.extend(clean_speech_errors(text, where))
            errors.extend(box_errors(text, where))

    # --- Maps and chapter references ----------------------------------------
    maps_root = root / "overlay/data/maps"
    gfx_header = root / "overlay/include/constants/event_objects.h"
    song_header = root / "overlay/include/constants/songs.h"
    gfx_ids = set()
    song_ids = set()
    if gfx_header.is_file():
        gfx_ids = set(
            re.findall(
                r"^#define\s+(OBJ_EVENT_GFX_\w+)\b",
                gfx_header.read_text(encoding="utf-8"),
                re.M,
            )
        )
    else:
        add("missing overlay/include/constants/event_objects.h")
    if song_header.is_file():
        song_ids = set(
            re.findall(
                r"^#define\s+(MUS_\w+)\b",
                song_header.read_text(encoding="utf-8"),
                re.M,
            )
        )
    else:
        add("missing overlay/include/constants/songs.h")

    c_sources = ""
    reformon_src = root / "overlay/src/reformon"
    if reformon_src.is_dir():
        for path in sorted(reformon_src.glob("*.c")):
            c_sources += path.read_text(encoding="utf-8") + "\n"

    dialogue_labels = 0
    if not maps_root.is_dir():
        add("missing overlay/data/maps")
    else:
        for map_json in sorted(maps_root.glob("*/map.json")):
            map_dir = map_json.parent
            map_name = map_dir.name
            data = json.loads(map_json.read_text(encoding="utf-8"))
            music = data.get("music")
            if music and music not in song_ids:
                add(f"map {map_name}: music {music!r} is not defined in songs.h")
            scripts_path = map_dir / "scripts.inc"
            scripts_text = (
                scripts_path.read_text(encoding="utf-8") if scripts_path.is_file() else ""
            )
            script_labels = set(re.findall(r"^([A-Za-z_]\w*)::", scripts_text, re.M))
            for obj in data.get("object_events", []):
                graphics = obj.get("graphics_id")
                if graphics and graphics not in gfx_ids:
                    add(
                        f"map {map_name}: object {obj.get('local_id')!r} uses unknown "
                        f"graphics_id {graphics!r}"
                    )
                script = obj.get("script")
                if script and script not in ("0", "NULL") and script not in script_labels:
                    add(
                        f"map {map_name}: object {obj.get('local_id')!r} uses missing "
                        f"script label {script!r}"
                    )
            text_path = map_dir / "text.inc"
            if text_path.is_file():
                try:
                    labels = parse_map_text(text_path.read_text(encoding="utf-8"))
                except ParseError as exc:
                    add(f"map {map_name}: {exc}")
                    labels = {}
                for label, text in sorted(labels.items()):
                    dialogue_labels += 1
                    errors.extend(
                        map_dialogue_errors(label, text, f"map {map_name} text {label}")
                    )
                for label in sorted(
                    set(re.findall(r"\b([A-Za-z_]\w*_Text_\w+)\b", scripts_text))
                ):
                    if label not in labels:
                        add(f"map {map_name}: script references missing text label {label}")
            else:
                add(f"map {map_name}: missing text.inc")
            for entry in re.findall(r"\bcallnative\s+(\w+)", scripts_text):
                if not re.search(
                    r"\b(?:void|u8|s8|u16|s16|u32|s32|int)\s+"
                    + re.escape(entry) + r"\s*\(",
                    c_sources,
                ):
                    add(f"map {map_name}: callnative {entry} has no C definition")
    stats["dialogue_labels"] = dialogue_labels
    return errors, stats


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Validate Reformon debate data, dialogue and chapter references."
    )
    parser.add_argument(
        "--root",
        type=Path,
        default=Path(__file__).resolve().parent.parent,
        help="repository root (default: the parent of tools/)",
    )
    args = parser.parse_args(argv)
    errors, stats = validate_content(args.root)
    if errors:
        for error in errors:
            print(f"[content] ERROR: {error}", file=sys.stderr)
        print(f"[content] {len(errors)} content check(s) failed", file=sys.stderr)
        return 1
    print(
        "[content] Content checks passed: "
        f"{stats.get('player_arguments', 0)} player arguments, "
        f"{stats.get('opponent_arguments', 0)} opponent arguments, "
        f"{stats.get('counters', 0)} counters, "
        f"{stats.get('evidence_records', 0)} evidence records, "
        f"{stats.get('audience_groups', 0)} audience groups, "
        f"{stats.get('dialogue_labels', 0)} dialogue labels"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
