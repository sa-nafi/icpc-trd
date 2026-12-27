#!/usr/bin/env python3
"""Generate VS Code .code-snippets files from C++ headers in content/.

Each subdirectory under content/ containing .h files becomes a matching
<category>.code-snippets file in the output directory. Hand-maintained files
such as snippets/templates.code-snippets are never modified or deleted.
"""

import argparse
import json
import pathlib
import re
import sys

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent

CATEGORY_PREFIX = {
    "combinatorial": "comb",
    "contest": "contest",
    "data-structures": "ds",
    "dp": "dp",
    "geometry": "geo",
    "graph": "graph",
    "math": "math",
    "number-theory": "nt",
    "numerical": "num",
    "strings": "str",
    "various": "var",
}

KNOWN_HEADER_KEYS = {
    "Author",
    "Date",
    "License",
    "Source",
    "Description",
    "Usage",
    "Time",
    "Status",
}

LATEX_SYMBOLS = [
    (r"\\le(?![a-zA-Z])", "<="),
    (r"\\ge(?![a-zA-Z])", ">="),
    (r"\\ne(?![a-zA-Z])", "!="),
    (r"\\cdot(?![a-zA-Z])", "*"),
    (r"\\times(?![a-zA-Z])", "x"),
    (r"\\pm(?![a-zA-Z])", "+/-"),
    (r"\\approx(?![a-zA-Z])", "~"),
    (r"\\equiv(?![a-zA-Z])", "=="),
    (r"\\Rightarrow(?![a-zA-Z])", "=>"),
    (r"\\dots(?![a-zA-Z])", "..."),
    (r"\\cup(?![a-zA-Z])", "union"),
    (r"\\cap(?![a-zA-Z])", "intersect"),
    (r"\\subseteq(?![a-zA-Z])", "<="),
    (r"\\in(?![a-zA-Z])", "in"),
    (r"\\emptyset(?![a-zA-Z])", "empty"),
    (r"\\mid(?![a-zA-Z])", "|"),
    (r"\\bmod(?![a-zA-Z])", "mod"),
    (r"\\alpha(?![a-zA-Z])", "alpha"),
    (r"\\phi(?![a-zA-Z])", "phi"),
    (r"\\pi(?![a-zA-Z])", "pi"),
    (r"\\mu(?![a-zA-Z])", "mu"),
    (r"\\lambda(?![a-zA-Z])", "lambda"),
    (r"\\sigma(?![a-zA-Z])", "sigma"),
    (r"\\epsilon(?![a-zA-Z])", "eps"),
    (r"\\log(?![a-zA-Z])", "log"),
    (r"\\min(?![a-zA-Z])", "min"),
    (r"\\max(?![a-zA-Z])", "max"),
    (r"\\gcd(?![a-zA-Z])", "gcd"),
    (r"\\cos(?![a-zA-Z])", "cos"),
    (r"\\int(?![a-zA-Z])", "int"),
    (r"\\sum(?![a-zA-Z])", "sum"),
    (r"\\prod(?![a-zA-Z])", "prod"),
    (r"\\lfloor\s*", "floor("),
    (r"\s*\\rfloor", ")"),
    (r"\\lceil\s*", "ceil("),
    (r"\s*\\rceil", ")"),
    (r"\\sqrt\{([^{}]*)\}", r"sqrt(\1)"),
    (r"\\sqrt\s+([A-Za-z0-9]+)", r"sqrt(\1)"),
    (r"\\text\{([^{}]*)\}", r"\1"),
    (r"\\pmod\{([^{}]*)\}", r"(mod \1)"),
    (r"\\pmod\s+([A-Za-z0-9]+)", r"(mod \1)"),
    (r"\\binom\{([^{}]*)\}\{([^{}]*)\}", r"C(\1, \2)"),
    (r"\\frac\{([^{}]*)\}\{([^{}]*)\}", r"(\1)/(\2)"),
    (r"\\,", " "),
]

LATEX_ESCAPES = [
    (r"\\_", "_"),
    (r"\\\{", "{"),
    (r"\\\}", "}"),
    (r"\\%", "%"),
    (r"\\&", "&"),
    (r"\\#", "#"),
    (r"\\\^\{\}", "^"),
    (r"\\\^", "^"),
]


def clean_latex(text: str) -> str:
    """Convert KACTL LaTeX documentation text into readable plain text."""
    text = re.sub(r"\\begin\{minipage\}\{[^}]*\}", " ", text)
    text = re.sub(r"\\end\{minipage\}", " ", text)
    text = re.sub(r"\\includegraphics\[[^\]]*\]\{[^}]*\}", " ", text)
    text = re.sub(r"\\includegraphics\{[^}]*\}", " ", text)
    text = re.sub(r"\\vspace\{[^}]*\}", " ", text)
    text = re.sub(r"\\\\", " ", text)
    text = text.replace("$", "")
    for pat, repl in LATEX_ESCAPES:
        text = re.sub(pat, repl, text)
    # Two passes handle simple nested LaTeX commands such as \frac containing \binom.
    for _ in range(2):
        for pat, repl in LATEX_SYMBOLS:
            text = re.sub(pat, repl, text)
    return re.sub(r"\s+", " ", text).strip()


def parse_header_fields(header: str) -> dict[str, str]:
    """Extract KACTL docblock fields (Description, Time, Usage, etc.)."""
    fields: dict[str, list[str]] = {}
    current_key = None

    for raw in header.splitlines():
        line = raw.strip()
        if line.startswith("*"):
            line = line[1:]
            if line.startswith(" "):
                line = line[1:]
        match = re.match(r"^([A-Za-z]+):\s*(.*)$", line)
        if match and match.group(1) in KNOWN_HEADER_KEYS:
            current_key = match.group(1)
            fields[current_key] = [match.group(2)] if match.group(2) else []
        elif current_key is not None and line.strip():
            fields[current_key].append(line.strip())

    return {key: " ".join(val).strip() for key, val in fields.items()}


def build_description(fields: dict[str, str], fallback: str) -> str:
    """Format snippet description from Description, Time, and Usage fields."""
    parts = []
    if "Description" in fields:
        desc = clean_latex(fields["Description"])
        if desc:
            if not desc.endswith((".", "!", "?")):
                desc += "."
            parts.append(desc)
    if "Time" in fields:
        time = clean_latex(fields["Time"]).rstrip(".")
        if time:
            parts.append(f"Time: {time}.")
    if "Usage" in fields:
        usage = clean_latex(fields["Usage"])
        if usage:
            parts.append(f"Usage: {usage}")
    return " ".join(parts) if parts else fallback


def escape_vscode_snippet(line: str) -> str:
    """Escape characters with special meaning in VS Code snippet syntax."""
    return line.replace("\\", "\\\\").replace("$", "\\$")


def transform_body(raw_body: str, header_path: pathlib.Path) -> list[str]:
    """Convert C++ header source body into VS Code snippet body lines."""
    if raw_body.startswith("#pragma once"):
        raw_body = raw_body[len("#pragma once"):]
    else:
        print(f"warning: missing leading #pragma once in {header_path}", file=sys.stderr)

    lines = []
    for line in raw_body.splitlines():
        line = re.sub(r"\s*/\*\*\s*keep-include\s*\*/\s*$", "", line)
        inc = re.match(r'^(\s*)#include\s+"([^"]+)"\s*$', line)
        if inc:
            indent, target = inc.group(1), inc.group(2)
            line = f"{indent}// requires: {target}"
        lines.append(escape_vscode_snippet(line.rstrip()))

    while lines and lines[0] == "":
        lines.pop(0)
    while lines and lines[-1] == "":
        lines.pop()

    return lines


def generate_all(content_dir: pathlib.Path) -> dict[str, tuple[str, int]]:
    """Build filename -> (json_text, snippet_count) mapping for all categories."""
    if not content_dir.is_dir():
        raise FileNotFoundError(f"Content directory not found: {content_dir}")

    category_dirs = sorted(
        p for p in content_dir.iterdir() if p.is_dir() and list(p.glob("*.h"))
    )

    seen_prefixes: dict[str, str] = {}
    generated: dict[str, tuple[str, int]] = {}

    for cat_dir in category_dirs:
        if cat_dir.name in CATEGORY_PREFIX:
            cat_prefix = CATEGORY_PREFIX[cat_dir.name]
        else:
            cat_prefix = cat_dir.name.lower()
            print(
                f"warning: unmapped category '{cat_dir.name}', using prefix '{cat_prefix}'",
                file=sys.stderr,
            )

        snippets = {}
        for header_path in sorted(cat_dir.glob("*.h")):
            text = header_path.read_text(encoding="utf-8")
            doc_match = re.match(r"/\*\*(.*?)\*/\s*", text, re.S)
            if doc_match:
                fields = parse_header_fields(doc_match.group(1))
                body_raw = text[doc_match.end():]
            else:
                print(
                    f"warning: missing /** ... */ header in {header_path}",
                    file=sys.stderr,
                )
                fields = {}
                body_raw = text.lstrip()

            stem = header_path.stem
            prefix = f"{cat_prefix}-{stem.lower()}"
            rel_label = f"{cat_dir.name}/{header_path.name}"
            if prefix in seen_prefixes:
                raise ValueError(
                    f"Duplicate snippet prefix '{prefix}': "
                    f"{seen_prefixes[prefix]} and {rel_label}"
                )
            seen_prefixes[prefix] = rel_label

            snippets[stem] = {
                "scope": "cpp",
                "prefix": prefix,
                "body": transform_body(body_raw, header_path),
                "description": build_description(fields, fallback=stem),
            }

        filename = f"{cat_dir.name}.code-snippets"
        json_text = json.dumps(snippets, indent=2, ensure_ascii=False) + "\n"
        generated[filename] = (json_text, len(snippets))

    return generated


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Generate VS Code .code-snippets files from content/*/*.h."
    )
    parser.add_argument(
        "--content-dir",
        type=pathlib.Path,
        default=REPO_ROOT / "content",
        help="Path to content directory (default: <repo>/content).",
    )
    parser.add_argument(
        "--out-dir",
        type=pathlib.Path,
        default=REPO_ROOT / "snippets",
        help="Output directory for .code-snippets files (default: <repo>/snippets).",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Check whether existing snippet files match generated output without writing.",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    try:
        generated = generate_all(args.content_dir)
    except (FileNotFoundError, ValueError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1

    if args.check:
        drifted = []
        for filename, (content, _) in generated.items():
            target = args.out_dir / filename
            if not target.exists():
                drifted.append(f"missing: {target}")
            elif target.read_text(encoding="utf-8") != content:
                drifted.append(f"outdated: {target}")
        if drifted:
            for item in drifted:
                print(item, file=sys.stderr)
            return 1
        total_snippets = sum(count for _, count in generated.values())
        print(f"OK: {len(generated)} files ({total_snippets} snippets) are up to date.")
        return 0

    args.out_dir.mkdir(parents=True, exist_ok=True)
    total_snippets = 0
    for filename, (content, count) in generated.items():
        target = args.out_dir / filename
        target.write_text(content, encoding="utf-8")
        total_snippets += count
        print(f"Wrote {target} ({count} snippets)")

    print(f"Done: {len(generated)} files, {total_snippets} snippets.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
