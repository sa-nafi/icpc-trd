# ICPC TRD

> Copy-pasteable C++ Team Reference Document (25-page A4 landscape PDF) and matching VS Code snippets for team **DIU\_AlmostThere** (Daffodil International University), forked from [KACTL](https://github.com/kth-competitive-programming/kactl).

Browse the compiled document in [main.pdf](./main.pdf), edit algorithms under [content/](./content/), or load ready-to-use snippets from [snippets/](./snippets/).

## Quick Start

```bash
# Build main.pdf (runs pdflatex twice so TOC and headers settle)
make main

# Regenerate VS Code snippets from content/*/*.h
make snippets

# Verify snippets/ matches content/
make snippets-check
```

## Repository Structure

`content/*/*.h` is the **single source of truth**. Both `snippets/*.code-snippets` and `main.pdf` are derived from it.

```text
.
├── content/
│   ├── main.tex              # Root LaTeX document (team info, logo, chapter order)
│   ├── diu.png               # Cover page logo
│   ├── tex/
│   │   ├── mainpkg.sty       # LaTeX styling, layout, and \mainimport macro (CC0)
│   │   ├── preprocessor.py   # Extracts docblocks, strips #pragma once, adds hash/lines (CC0)
│   │   └── hash.sh           # Computes 6-char whitespace/comment-insensitive MD5 hash
│   └── <category>/
│       ├── chapter.tex       # Chapter heading, notes, and \mainimport directives
│       └── *.h               # C++ algorithm headers (132 total)
├── scripts/
│   └── generate_snippets.py  # Generates snippets/<category>.code-snippets from content/
├── snippets/
│   ├── *.code-snippets       # 11 generated category files (132 snippets)
│   └── templates.code-snippets  # Hand-maintained CP templates (C++, Go, Python, Rust)
├── .vscode/
│   └── settings.json         # LaTeX Workshop build recipes
├── Makefile
└── main.pdf                  # Built 25-page reference PDF (tracked in git)
```

## Contents & Snippet Prefixes

Every header under `content/` is included in [main.pdf](./main.pdf) (132/132) and exported to a matching VS Code snippet file.

| Chapter | Directory | Headers | Snippet file | Prefix | Extra files |
| --- | --- | ---: | --- | --- | --- |
| Contest | [content/contest/](./content/contest/) | 1 | `contest.code-snippets` | `contest-` | `troubleshoot.txt` |
| Math | [content/math/](./content/math/) | 1 | `math.code-snippets` | `math-` | — |
| Data Structures | [content/data-structures/](./content/data-structures/) | 15 | `data-structures.code-snippets` | `ds-` | — |
| Numerical | [content/numerical/](./content/numerical/) | 9 | `numerical.code-snippets` | `num-` | — |
| Number Theory | [content/number-theory/](./content/number-theory/) | 19 | `number-theory.code-snippets` | `nt-` | — |
| Combinatorial | [content/combinatorial/](./content/combinatorial/) | 8 | `combinatorial.code-snippets` | `comb-` | `factorial.tex` |
| Graph | [content/graph/](./content/graph/) | 22 | `graph.code-snippets` | `graph-` | — |
| Geometry | [content/geometry/](./content/geometry/) | 25 | `geometry.code-snippets` | `geo-` | `chapter.tex` quick guide, `.pdf` figures |
| Strings | [content/strings/](./content/strings/) | 10 | `strings.code-snippets` | `str-` | — |
| DP | [content/dp/](./content/dp/) | 12 | `dp.code-snippets` | `dp-` | — |
| Various | [content/various/](./content/various/) | 10 | `various.code-snippets` | `var-` | — |
| **Total** | — | **132** | **11 generated + `templates.code-snippets`** | — | All 132 included in `main.pdf` |

## Building the PDF

### Prerequisites

- `make`, `python3`, and `pdflatex` (must support `-shell-escape`)
- GNU `cpp` and `md5sum` (invoked by [hash.sh](./content/tex/hash.sh) during PDF builds)
- LaTeX packages imported in [mainpkg.sty](./content/tex/mainpkg.sty): `listings`, `framed`, `geometry`, `multicol`, `fancyhdr`, `amsmath`/`amssymb`/`amsbsy`, `tocloft`, `titletoc`, `ifthen`, `courier`, `graphicx`, `fix-cm`, `paralist`, `enumitem`, `parskip`, `xcolor`, `ulem`, `hyperref`

> **Tip:** On minimal TeX Live installations, `tocloft` and `titletoc` are the most common missing packages. If `pdflatex` reports `File 'tocloft.sty' not found`, install the corresponding TeX Live package (for example, `texlive-tocloft` or `texlive-latex-extra`) and re-run `make main`.

### Makefile Commands

| Command | Purpose |
| --- | --- |
| `make main` | Build `main.pdf` (runs `pdflatex` twice for TOC and page headers) |
| `make fast` | Build `main.pdf` quickly with a single `pdflatex` pass |
| `make clean` | Remove intermediate files in `build/` |
| `make veryclean` | Run `clean` and delete `main.pdf` |
| `make showexcluded` | List `.h`/`.py`/`.java` files under `content/` not imported by any `chapter.tex` |
| `make snippets` | Regenerate all 11 category `.code-snippets` files in `snippets/` |
| `make snippets-check` | Fail if any generated snippet file is missing or out of date |
| `make help` | Print available targets |

### VS Code LaTeX Workshop

If you use the LaTeX Workshop extension in VS Code, [.vscode/settings.json](./.vscode/settings.json) configures three build recipes with `build/` as the output directory:

- `Makefile (main)` — full two-pass build
- `Makefile (fast)` — single-pass build
- `pdflatex (document)` — direct `pdflatex` build with SyncTeX enabled

### Page Budget

Keep [main.pdf](./main.pdf) compact for printed ICPC use. The current build is **25 pages total** (A4 landscape, cover page included) with zero LaTeX errors, warnings, or overfull boxes.

## Using VS Code Snippets

### Loading Snippets

Copy the `.code-snippets` files you want from [snippets/](./snippets/) into either:

- **User snippets (global):** VS Code → *Preferences: Configure Snippets* folder, or
- **Workspace snippets (project-only):** your contest workspace's `.vscode/` directory.

### Trigger Prefixes

- **Generated algorithm snippets:** `<prefix>-<lowercase-stem>`, for example `ds-fenwicktree`, `nt-modpow`, or `geo-convexhull`.
- **Hand-maintained starter templates** in [templates.code-snippets](./snippets/templates.code-snippets):
  - `cpptemplate` — C++ (`#include <bits/stdc++.h>`, `using namespace std;`, `#define ll long long`)
  - `gotemplate` — Go with buffered `bufio` reader/writer
  - `pytemplate` — Python
  - `rstemplate` — Rust with whitespace `Scanner`

`scripts/generate_snippets.py` never modifies or deletes hand-maintained files like `templates.code-snippets`. When generating snippets, it strips `#pragma once`, removes `/** keep-include */` markers, and turns relative `#include "..."` lines into `// requires: ...` comments.

### Type Alias Convention (`ll` and `ull`)

Headers use short integer type aliases to stay compact and readable:

- **`ll` (`long long`):** Used across 69 headers (including docblock `Usage:` examples) and defined in `cpptemplate` (`#define ll long long`).
- **`ull` (`unsigned long long`):** Used in 7 headers — [Factor.h](./content/number-theory/Factor.h), [MillerRabin.h](./content/number-theory/MillerRabin.h), [ModSum.h](./content/number-theory/ModSum.h), [Hashing.h](./content/strings/Hashing.h), [strings/LCS.h](./content/strings/LCS.h), [Bitset.h](./content/various/Bitset.h), and [FastMod.h](./content/various/FastMod.h). Add `#define ull unsigned long long` (or `using ull = unsigned long long;`) when using these snippets.

## Adding or Updating an Algorithm

1. **Create or edit the header** at `content/<category>/<Name>.h`:
   - Start the file with `#pragma once`.
   - Follow it with a `/** ... */` docblock. `Author` and `Description` are required by [preprocessor.py](./content/tex/preprocessor.py); `Source`, `Usage`, `Time`, `Memory`, `License`, `Status`, `Date`, and `Details` are optional.
   - Use `ll` for `long long` and `ull` for `unsigned long long`.
   - Format with tabs (`tabsize=2` in the PDF) and keep lines within ~63 characters so code fits cleanly in the 3-column layout.
   - Add `/** keep-include */` at the end of an `#include` line if it should remain visible in the PDF listing.
2. **Register new headers in the chapter file:** add `\mainimport{<Name>.h}` to `content/<category>/chapter.tex` (and check for stray files with `make showexcluded`).
3. **Regenerate and verify snippets:**
   ```bash
   make snippets && make snippets-check
   ```
4. **Rebuild the PDF:**
   ```bash
   make main
   ```

To customize team name, university, logo ([diu.png](./content/diu.png)), syntax colors (`\enablecolors`), or chapter order, edit [main.tex](./content/main.tex). For print alignment, insert `\columnbreak`, `\hardcolumnbreak`, or `\newpage` in the relevant `chapter.tex`.

## Code Hashing

During PDF builds, [preprocessor.py](./content/tex/preprocessor.py) runs [hash.sh](./content/tex/hash.sh) (`cpp -dD -P -fpreprocessed | tr -d '[:space:]' | md5sum | cut -c-6`) to display a 6-character MD5 hash and line count in the top-right corner of each algorithm. Because hashing strips whitespace and comments, you can use it to confirm you transcribed an algorithm accurately during a contest:

```bash
sh content/tex/hash.sh < path/to/file.cpp
```

> **Note:** If you pipe a header that starts with `#pragma once`, `cpp` prints a harmless warning to stderr while still writing the 6-character hash to stdout.

## Credits & License

Forked from [KACTL](https://github.com/kth-competitive-programming/kactl) (KTH Royal Institute of Technology). There is no root `LICENSE` file in this repository; inherited build files [mainpkg.sty](./content/tex/mainpkg.sty) and [preprocessor.py](./content/tex/preprocessor.py) retain their original `CC0` headers.
