from pathlib import Path


def repl(path, old, new):
    p = Path(path)
    s = p.read_text(encoding="utf-8")
    n = s.count(old)
    if n != 1:
        raise SystemExit("mismatch in %s: %d matches for %r" % (path, n, old[:50]))
    p.write_text(s.replace(old, new), encoding="utf-8")


repl(
    "scripts/fetch-base-rom.sh",
    "#   REFORMON_ASSETS_PATH   path of the ROM inside that repository\n#                          (default: pokefirered.gba)\n",
    "#   REFORMON_ASSETS_PATH   path of the ROM inside that repository\n#                          (default: pokefirered.gba; spaces and other\n#                          special characters are allowed)\n",
)
repl(
    "scripts/fetch-base-rom.sh",
    'TOKEN="${REFORMON_ASSETS_TOKEN:-}"\n',
    '# Percent-encode the path so a file name with spaces, parentheses or other\n# special characters still forms a valid URL. Slashes stay as separators.\nurlencode_path() {\n  local LC_ALL=C s="$1" out="" c i\n  for ((i = 0; i < ${#s}; i++)); do\n    c="${s:i:1}"\n    case "$c" in\n      [a-zA-Z0-9._~/-]) out+="$c" ;;\n      *) printf -v c \'%%%02X\' "\'$c"; out+="$c" ;;\n    esac\n  done\n  printf \'%s\' "$out"\n}\n\nTOKEN="${REFORMON_ASSETS_TOKEN:-}"\n',
)
repl(
    "scripts/fetch-base-rom.sh",
    'URL="https://api.github.com/repos/$ASSETS_REPO/contents/$ASSETS_PATH"\n',
    'ENCODED_PATH="$(urlencode_path "$ASSETS_PATH")"\nURL="https://api.github.com/repos/$ASSETS_REPO/contents/$ENCODED_PATH"\n',
)
repl(
    "docs/BUILDING.md",
    "3. Upload your legally dumped `pokefirered.gba` to its root (Add file \u2192\n   Upload files) and commit. The file stays private.\n",
    "3. Upload your legally dumped ROM to its root (Add file \u2192 Upload files)\n   and commit. Keep the name simple, for example `pokefirered.gba`. The\n   name only has to match `REFORMON_ASSETS_PATH` in step 3. The file stays\n   private.\n",
)
repl(
    "docs/BUILDING.md",
    "| `REFORMON_ASSETS_PATH` | `pokefirered.gba` |\n",
    "| `REFORMON_ASSETS_PATH` | name of the ROM file in the assets repository, for example `pokefirered.gba` (spaces and other special characters are allowed) |\n",
)
repl(
    "CHANGELOG.md",
    "- Project licence set to GNU GPL v3.0 in `LICENSE` (replacing the MIT\n  licence); README, CONTRIBUTING and `docs/THIRD_PARTY.md` updated to match.\n",
    "- Project licence set to GNU GPL v3.0 in `LICENSE` (replacing the MIT\n  licence); README, CONTRIBUTING and `docs/THIRD_PARTY.md` updated to match.\n- `scripts/fetch-base-rom.sh` now percent-encodes `REFORMON_ASSETS_PATH`\n  before it calls the GitHub API, so the ROM file in the private assets\n  repository may have spaces, parentheses or other special characters in\n  its name. `docs/BUILDING.md` section 11 describes the path variable.\n",
)
print("replacements applied")
