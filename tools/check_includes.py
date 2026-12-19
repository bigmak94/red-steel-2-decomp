#!/usr/bin/env python3
"""Find #include lines that only resolve on a case-insensitive file system.

  python tools/check_includes.py            # summary, exit code 1 if anything is found
  python tools/check_includes.py -v         # every include line concerned

Windows and the default macOS file system ignore case, Linux does not. A header folder that is `os` in git
while the sources say `#include <revolution/OS/OSTime.h>` builds on Windows and fails elsewhere. This script
resolves every include the way the compiler does (the including file's own folder, then the include folders of
the file's flag profile in tools/fmatch_flags.json), follows the headers it finds, and reports each include
whose spelling differs from the path stored in git.

It reads tracked files only (`git ls-files`), because git's spelling is what a fresh clone gets.
"""
import argparse
import json
import re
import subprocess
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*([<"])([^>"]+)[>"]', re.M)
SOURCES = (".c", ".cpp", ".cp")


def tracked():
    out = subprocess.run(["git", "ls-files", "src", "include"], capture_output=True, text=True, cwd=ROOT).stdout
    return [l for l in out.split("\n") if l]


def include_dirs(src, flags):
    """Include folders of a source file, as tools/fmatch.py chooses them."""
    parts = src.split("/")
    prof = None
    if parts[1] == "sdk" and len(parts) > 3:
        prof = flags.get("sdk_" + parts[2]) or flags.get("sdk")
    elif parts[1] == "Magma":
        prof = flags.get("magma")
    dirs = list((prof or {}).get("include", [])) or ["include"]
    if parts[1] == "Ai2CppWiiFinal":
        dirs.append("src/Ai2CppWiiFinal")
    return dirs


def normalise(path):
    out = []
    for part in path.split("/"):
        if part == "..":
            if out:
                out.pop()
        elif part and part != ".":
            out.append(part)
    return "/".join(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()

    files = tracked()
    exact = set(files)
    folded = {}
    clashes = defaultdict(set)
    for f in files:
        folded.setdefault(f.lower(), f)
        clashes[f.lower()].add(f)
    flags = json.loads((ROOT / "tools" / "fmatch_flags.json").read_text(encoding="utf-8"))

    found = defaultdict(set)         # (spelling in the include, spelling in git) -> including files
    seen = set()

    def walk(path, dirs):
        if (path, dirs) in seen:
            return
        seen.add((path, dirs))
        text = (ROOT / path).read_text(encoding="latin-1")
        here = path.rsplit("/", 1)[0]
        for quote, name in INCLUDE.findall(text):
            name = name.replace("\\", "/")
            search = ([here] + list(dirs)) if quote == '"' else (list(dirs) + [here])
            hit = loose = None
            for d in search:
                cand = normalise(d + "/" + name)
                if cand in exact:
                    hit = cand
                    break
                if loose is None and cand.lower() in folded:
                    loose = (cand, folded[cand.lower()])
            if hit:
                walk(hit, dirs)
            elif loose:
                found[loose].add(path)
                walk(loose[1], dirs)

    sources = [f for f in files if f.startswith("src/") and f.endswith(SOURCES)]
    for s in sources:
        walk(s, tuple(include_dirs(s, flags)))

    twins = [sorted(v) for v in clashes.values() if len(v) > 1]
    for t in twins:
        print("paths that differ only by case: " + ", ".join(t))

    # Say which path component is spelled differently, so a folder that is wrong shows up once.
    component = Counter()
    for (want, have), users in found.items():
        w, h = want.split("/"), have.split("/")
        for i, (a, b) in enumerate(zip(w, h)):
            if a != b:
                component[("/".join(h[:i + 1]), "/".join(w[:i + 1]))] += 1
    print("%d source files checked, %d include paths resolve only when case is ignored" % (len(sources), len(found)))
    for (have, want), n in sorted(component.items()):
        print("  in git: %-52s included as: %-52s (%d paths)" % (have, want, n))
    if args.verbose:
        for (want, have), users in sorted(found.items()):
            print("  %s  (git: %s)  from %s%s" % (want, have, sorted(users)[0],
                                               " and %d more" % (len(users) - 1) if len(users) > 1 else ""))
    return 1 if found or twins else 0


if __name__ == "__main__":
    sys.exit(main())
