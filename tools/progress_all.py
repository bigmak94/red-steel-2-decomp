#!/usr/bin/env python3
"""
Whole-project progress tally (game scripts RSO + main.dol engine, Magma UI, libraries).

  python tools/progress_all.py scan      # run fmatch on every tracked source file -> build/progress_raw.json
  python tools/progress_all.py report    # aggregate -> docs/site/data/progress.json + docs/PROGRESS.md
  python tools/progress_all.py           # both

`scan` needs the extracted game and a configured build (it compiles every file and diffs it against the
original). `report` only needs build/progress_raw.json and the symbol files in config/.

Environment: JOBS (default 6) = parallel fmatch processes.
"""
import datetime
import json
import os
import re
import subprocess
import sys
from collections import defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RAW = ROOT / "build" / "progress_raw.json"
SITE_JSON = ROOT / "docs" / "site" / "data" / "progress.json"
PROGRESS_MD = ROOT / "docs" / "PROGRESS.md"
DOL_SYMS = ROOT / "config" / "RD2E41" / "symbols.txt"
RSO_SYMS = ROOT / "config" / "RD2E41" / "Ai2CppWiiFinal" / "symbols.txt"
PACKETS_DOL = ROOT / "build" / "packets_dol.json"
if not PACKETS_DOL.exists():
    PACKETS_DOL = ROOT / "tools" / "packets_dol.json"  # tracked copy
PACKETS_RSO = ROOT / "tools" / "packets_rso.json"
SKIP_DIRS = ("src/Magma/_examples/", "src/Magma/_scratch/")
LINE = re.compile(r"^\[(OK|\s*[\d.]+%|[^\]]*)\]\s+(.+?)(?: \(target size (\d+), yours (\d+)\))?$", re.M)

# Parts of main.dol by address (docs/VR_PORT_PLAN.md, docs/MAIN_DOL_LIBS_MAP.md). First match wins.
DOL_AREAS = [
    ("libs",   "libjpeg 7",                          0x80041C2C, 0x8006558C),
    ("engine", "LyN engine + game core",             0x80004000, 0x802A57E4),
    ("libs",   "Runtime, MSL C, MetroTRK",           0x802A57E4, 0x802BE0A0),
    ("libs",   "Nintendo RVL SDK",                   0x802BE0A0, 0x80373B80),
    ("bink",   "Bink 1 video",                       0x80373B80, 0x80385988),
    ("magma",  "Ubisoft Wii system layer",           0x80385988, 0x8038DCE4),
    ("magma",  "Magma UI middleware",                0x8038DCE4, 0x8041E2D0),
    ("magma",  "edgeAnim",                           0x8041E2D0, 0x8042216C),
]
AREA_TITLES = {
    "scripts": "Game scripts (Ai2CppWiiFinal.rso)",
    "engine": "LyN engine + game core (main.dol)",
    "magma": "Magma UI, Wii system layer, edgeAnim (main.dol)",
    "libs": "Nintendo SDK, MSL, runtime, libjpeg (main.dol)",
    "bink": "Bink 1 video (main.dol)",
    "other": "Other main.dol code",
}


def tracked_sources():
    out = subprocess.run(["git", "ls-files", "src"], capture_output=True, text=True, cwd=ROOT).stdout.split("\n")
    return sorted(f for f in out if f.endswith((".cpp", ".c", ".cp")) and not f.startswith(SKIP_DIRS))


def check(f):
    p = subprocess.run([sys.executable, str(ROOT / "tools/fmatch.py"), "check", f, "-q"],
                       capture_output=True, text=True, cwd=ROOT)
    if "COMPILE ERROR" in p.stdout:
        return f, None
    res = {}
    for m in LINE.finditer(p.stdout):
        st, name = m.group(1).strip(), m.group(2).strip()
        if st == "OK":
            pct = 100.0
        elif st.endswith("%"):
            pct = float(st[:-1])
        else:
            pct = -1.0  # compiled, but no original function of that name to compare with
        res[name] = pct
    return f, res


def scan():
    files = tracked_sources()
    raw = {}
    done = 0
    with ThreadPoolExecutor(int(os.environ.get("JOBS", "6"))) as ex:
        for f, res in ex.map(check, files):
            raw[f] = res
            done += 1
            if done % 100 == 0:
                print(f"{done}/{len(files)}", flush=True)
    RAW.parent.mkdir(parents=True, exist_ok=True)
    head = subprocess.run(["git", "rev-parse", "--short", "HEAD"], capture_output=True, text=True, cwd=ROOT).stdout.strip()
    json.dump({"commit": head, "date": datetime.date.today().isoformat(), "files": raw}, open(RAW, "w"))
    print(f"scanned {len(files)} files, compile errors: {sum(v is None for v in raw.values())}")


def load_syms(path, text_only_prefix=".text"):
    """name -> (addr, size) for every function symbol."""
    syms = {}
    for l in open(path, encoding="utf-8"):
        if "type:function" not in l:
            continue
        m = re.match(r"(.+?) = (\.\w+):0x([0-9A-Fa-f]+);.*?size:0x([0-9A-Fa-f]+)", l)
        if m:
            syms[m.group(1)] = (int(m.group(3), 16), int(m.group(4), 16))
    return syms


def dol_area(addr):
    for key, label, a, b in DOL_AREAS:
        if a <= addr < b:
            return key, label
    return "other", "Other main.dol code"


def bucket(pct):
    if pct >= 100: return "exact"
    if pct >= 95: return "95-99"
    if pct >= 80: return "80-95"
    if pct >= 0: return "<80"
    return "unscored"


def report():
    raw = json.load(open(RAW))
    dol, rso = load_syms(DOL_SYMS), load_syms(RSO_SYMS)

    # Which packet / subsystem owns each function (when the packet tables are present).
    fn_packet, packet_info, packet_fns = {}, {}, defaultdict(list)
    if PACKETS_DOL.exists():
        cur = {a: n for n, (a, s) in dol.items()}
        for p in json.load(open(PACKETS_DOL)):
            packet_info[p["id"]] = {"sub": p.get("sub", ""), "difficulty": p.get("difficulty", ""), "nfn": p["nfn"],
                                    "bytes": p.get("total_size", 0), "files": [f["path"] for f in p.get("files", [])]}
            for fn in p["functions"]:
                name = cur.get(int(fn["addr"], 16), fn["name"])
                fn_packet[("dol", name)] = p["id"]
                packet_fns[p["id"]].append(name)
    for p in json.load(open(PACKETS_RSO)):
        packet_info[p["id"]] = {"sub": (p.get("classes") or [""])[-1], "difficulty": "", "nfn": p["nfn"], "bytes": p.get("bytes", 0)}
        for fn in p["functions"]:
            fn_packet[("rso", fn)] = p["id"]
            packet_fns[p["id"]].append(fn)

    # Best score per function, and the file that holds it.
    best = {}
    file_rows = []
    errors = []
    for f, res in sorted(raw["files"].items()):
        mod = "rso" if f.startswith("src/Ai2CppWiiFinal/") else "dol"
        syms = rso if mod == "rso" else dol
        if res is None:
            errors.append(f)
            file_rows.append({"path": f, "error": True})
            continue
        row = {"path": f, "n": 0, "exact": 0}
        for name, pct in res.items():
            if name not in syms:
                continue
            row["n"] += 1
            if pct >= 100:
                row["exact"] += 1
            k = (mod, name)
            if pct > best.get(k, (-2, ""))[0]:
                best[k] = (pct, f)
        file_rows.append(row)

    # Totals per area.
    areas = {}
    def area(key):
        return areas.setdefault(key, {"key": key, "title": AREA_TITLES[key], "fns": 0, "bytes": 0, "written": 0,
                                      "written_bytes": 0, "exact": 0, "exact_bytes": 0,
                                      "buckets": defaultdict(int), "parts": {}})
    def add(a, part, mod, name, size):
        a["fns"] += 1; a["bytes"] += size
        pr = a["parts"].setdefault(part, {"fns": 0, "bytes": 0, "written": 0, "exact": 0, "exact_bytes": 0})
        pr["fns"] += 1; pr["bytes"] += size
        b = best.get((mod, name))
        if b is None:
            a["buckets"]["no source"] += 1
            return
        a["written"] += 1; a["written_bytes"] += size; pr["written"] += 1
        a["buckets"][bucket(b[0])] += 1
        if b[0] >= 100:
            a["exact"] += 1; a["exact_bytes"] += size; pr["exact"] += 1; pr["exact_bytes"] += size

    for name, (addr, size) in rso.items():
        add(area("scripts"), "Game scripts", "rso", name, size)
    sub_of = {}
    for (mod, name), pid in fn_packet.items():
        if mod == "dol":
            sub_of[name] = packet_info[pid]["sub"]
    for name, (addr, size) in dol.items():
        if addr < 0x80004000 or addr >= 0x8042216C:
            continue
        key, label = dol_area(addr)
        part = label
        if key == "engine":
            s = sub_of.get(name, "")
            part = s.split(":")[-1] if s else "other"
            if part == "?":
                part = "other"
        add(area(key), part, "dol", name, size)

    # Packets: the unit of work a contributor can claim.
    packets = []
    for pid, info in packet_info.items():
        mod = "rso" if pid.startswith("P") else "dol"
        syms = rso if mod == "rso" else dol
        fns = sorted(packet_fns[pid], key=lambda n: syms.get(n, (0, 0))[0])
        sc = [best.get((mod, n), (None, ""))[0] for n in fns]
        exact = sum(1 for s in sc if s is not None and s >= 100)
        files = sorted({best[(mod, n)][1] for n in fns if (mod, n) in best}) or info.get("files", [])
        open_fns = [[n, None if s is None else round(s, 1), syms.get(n, (0, 0))[1]]
                    for n, s in zip(fns, sc) if s is None or s < 100]
        packets.append({"id": pid, "sub": info["sub"], "difficulty": info["difficulty"], "nfn": len(fns),
                        "exact": exact, "missing": sum(1 for s in sc if s is None),
                        "weak": sum(1 for s in sc if s is not None and s < 90), "bytes": info["bytes"], "files": files,
                        "open": open_fns})
    packets.sort(key=lambda p: p["id"])

    order = ["scripts", "engine", "magma", "libs", "bink", "other"]
    out_areas = []
    for k in order:
        if k in areas:
            a = areas[k]
            a["buckets"] = dict(a["buckets"])
            a["parts"] = [dict(name=n, **v) for n, v in sorted(a["parts"].items(), key=lambda kv: -kv[1]["bytes"])]
            out_areas.append(a)
    tot = {f: sum(a[f] for a in out_areas) for f in ("fns", "bytes", "written", "written_bytes", "exact", "exact_bytes")}
    data = {"commit": raw["commit"], "date": raw["date"], "total": tot, "areas": out_areas, "packets": packets,
            "files": file_rows, "compile_errors": errors}
    SITE_JSON.parent.mkdir(parents=True, exist_ok=True)
    json.dump(data, open(SITE_JSON, "w"), separators=(",", ":"))

    # Markdown summary for people reading the repo on GitHub.
    def pc(a, b):
        return f"{100 * a / b:.1f}%" if b else "-"
    L = [f"# Progress", "",
         f"Generated by `python tools/progress_all.py` at commit `{raw['commit']}` ({raw['date']}). "
         "A function counts as *exact* when the code compiled from this repository is identical to the original, "
         "instruction for instruction. *Written* means source exists and compiles, exact or not.", "",
         "| Area | Functions | Written | Exact | Exact (functions) | Exact (code bytes) |", "|---|--:|--:|--:|--:|--:|"]
    for a in out_areas:
        L.append(f"| {a['title']} | {a['fns']:,} | {a['written']:,} | {a['exact']:,} | {pc(a['exact'], a['fns'])} | {pc(a['exact_bytes'], a['bytes'])} |")
    L.append(f"| **Total** | **{tot['fns']:,}** | **{tot['written']:,}** | **{tot['exact']:,}** | **{pc(tot['exact'], tot['fns'])}** | **{pc(tot['exact_bytes'], tot['bytes'])}** |")
    L += ["", "The library row is counted with the strict checker, which under-counts imported SDK code whose data symbols "
          "are not named yet; see `docs/MAIN_DOL_SDK_IMPORT.md`.", ""]
    for a in out_areas:
        L += [f"## {a['title']}", "", "Functions that are not exact yet, by how close they are:", "",
              "| Exact | 95-99% | 80-95% | below 80% | Unscored | No source |", "|--:|--:|--:|--:|--:|--:|",
              "| " + " | ".join(f"{a['buckets'].get(b, 0):,}" for b in ("exact", "95-99", "80-95", "<80", "unscored", "no source")) + " |", ""]
        if len(a["parts"]) > 1:
            L += ["| Part | Functions | Written | Exact | Exact (code bytes) |", "|---|--:|--:|--:|--:|"]
            for p in a["parts"]:
                L.append(f"| {p['name']} | {p['fns']:,} | {p['written']:,} | {p['exact']:,} | {pc(p['exact_bytes'], p['bytes'])} |")
            L.append("")
    L += ["## Work packets with open functions", "",
          "A packet is a group of neighbouring functions (one or two source files) sized for one sitting. "
          "The full list, with every open function, is on the project site.", "",
          "| Packet | Subsystem | Functions | Exact | Below 90% | No source | Files |", "|---|---|--:|--:|--:|--:|---|"]
    for p in packets:
        if p["exact"] < p["nfn"]:
            fl = ", ".join(f"`{Path(f).name}`" for f in p["files"][:3]) + (" ..." if len(p["files"]) > 3 else "")
            L.append(f"| {p['id']} | {p['sub']} | {p['nfn']} | {p['exact']} | {p['weak']} | {p['missing']} | {fl} |")
    PROGRESS_MD.write_text("\n".join(L) + "\n", encoding="utf-8")

    # Status table in the README, between the progress markers.
    readme = ROOT / "README.md"
    rt = readme.read_text(encoding="utf-8")
    s, e = "<!-- progress:start -->", "<!-- progress:end -->"
    if s in rt and e in rt:
        T = [f"Measured {raw['date']} at commit `{raw['commit']}`:", "",
             "| Part | Functions | Written | Exact | Exact, by code size |", "|---|--:|--:|--:|--:|"]
        for a in out_areas:
            T.append(f"| {a['title']} | {a['fns']:,} | {pc(a['written'], a['fns'])} | {pc(a['exact'], a['fns'])} | {pc(a['exact_bytes'], a['bytes'])} |")
        T.append(f"| **Total** | **{tot['fns']:,}** | **{pc(tot['written'], tot['fns'])}** | **{pc(tot['exact'], tot['fns'])}** | **{pc(tot['exact_bytes'], tot['bytes'])}** |")
        rt = rt[:rt.index(s) + len(s)] + "\n" + "\n".join(T) + "\n" + rt[rt.index(e):]
        readme.write_text(rt, encoding="utf-8")
    print(f"total exact {tot['exact']:,} / {tot['fns']:,} functions ({pc(tot['exact'], tot['fns'])}), "
          f"bytes {pc(tot['exact_bytes'], tot['bytes'])}; compile errors: {len(errors)}")
    for a in out_areas:
        print(f"  {a['title']}: exact {a['exact']:,} / written {a['written']:,} / {a['fns']:,}  bytes {pc(a['exact_bytes'], a['bytes'])}")


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else "all"
    if cmd in ("scan", "all"):
        scan()
    if cmd in ("report", "all"):
        report()
