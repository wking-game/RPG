#!/usr/bin/env python3
"""Mechanische Prüfungen ohne KI. Nur Standardbibliothek.

  python work/check.py            alles
  python work/check.py sizes      größte Markdown-Dateien (Token = Bytes/4, SCHÄTZUNG)
  python work/check.py links      kaputte relative Markdown-Links
  python work/check.py index      docs/*.md, die nicht in docs/INDEX.md vorkommen
  python work/check.py entry      Größe des Pflicht-Einstiegs (L0+L1)
Exit-Code 1, wenn links oder index Fehler melden.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SKIP = {".git", "game", "Assets", "node_modules", "Intermediate", "Binaries", "Saved"}
ENTRY = ["CLAUDE.md", "AGENTS.md", "work/STATUS.md", "work/BOARD.md", "docs/INDEX.md"]
BIG = 20 * 1024


def md_files():
    for p in ROOT.rglob("*.md"):
        if not (set(p.relative_to(ROOT).parts) & SKIP):
            yield p


def est_tokens(nbytes):
    return nbytes // 4  # grobe Schätzung, kein echter Tokenizer


def sizes():
    rows = sorted(((p.stat().st_size, p) for p in md_files()), reverse=True)
    print("== Größte Markdown-Dateien (Token geschätzt = Bytes/4) ==")
    for size, p in rows[:15]:
        flag = "  <-- >20 KB, nur abschnittsweise lesen" if size > BIG else ""
        print(f"{size/1024:8.1f} KB  ~{est_tokens(size):7d} Tok  {p.relative_to(ROOT)}{flag}")
    return 0


LINK = re.compile(r"\[[^\]]*\]\(([^)\s]+)\)")


def links():
    bad = 0
    for p in md_files():
        if p.stat().st_size > 300 * 1024:
            continue  # Gesamtdokumentation überspringen
        text = p.read_text(encoding="utf-8", errors="replace")
        for target in LINK.findall(text):
            if re.match(r"^(https?:|mailto:|#)", target):
                continue
            path = target.split("#")[0]
            if not path:
                continue
            if not (p.parent / path).exists():
                print(f"KAPUTT {p.relative_to(ROOT)} -> {target}")
                bad += 1
    print(f"== Links: {bad} kaputt ==")
    return 1 if bad else 0


def index():
    idx = ROOT / "docs" / "INDEX.md"
    if not idx.exists():
        print("docs/INDEX.md fehlt")
        return 1
    text = idx.read_text(encoding="utf-8")
    missing = []
    for p in sorted((ROOT / "docs").glob("*.md")):
        if p.name == "INDEX.md":
            continue
        stem = p.name
        # Sammelzeilen wie 18_…20_kapitel_*: Nummernpräfix genügt
        prefix = p.name.split("_")[0]
        if stem not in text and f"{prefix}_" not in text and f"`{prefix}" not in text:
            missing.append(p.name)
    for m in missing:
        print(f"NICHT IM INDEX docs/{m}")
    print(f"== Index: {len(missing)} fehlen ==")
    return 1 if missing else 0


def entry():
    total = 0
    print("== Pflicht-Einstieg (L0+L1) ==")
    for rel in ENTRY:
        p = ROOT / rel
        if p.exists():
            total += p.stat().st_size
            print(f"{p.stat().st_size/1024:6.1f} KB  {rel}")
        else:
            print(f"   fehlt   {rel}")
    print(f"Summe {total/1024:.1f} KB  ~{est_tokens(total)} Tok (Schätzung)")
    return 0


def main():
    cmds = {"sizes": sizes, "links": links, "index": index, "entry": entry}
    arg = sys.argv[1] if len(sys.argv) > 1 else "all"
    if arg != "all" and arg not in cmds:
        print(__doc__)
        return 2
    rc = 0
    for name in ([arg] if arg != "all" else cmds):
        rc |= cmds[name]()
        print()
    return rc


if __name__ == "__main__":
    sys.exit(main())
