#!/usr/bin/env python3
"""List, check and extract the "BIG file" archives of Red Steel 2 (LyN engine, magic "ABE").

The disc holds three archives of the same container format: RS2.bbf (the main archive), RS2.wii.sns.BF
(sounds) and RS2.$hd$.bik.BF (videos). The last two are "shadow" archives: the main archive holds a small
shortcut entry for every sound and video, and the data itself is in the shadow archive under the same key.
docs/FILE_FORMATS.md documents the format field by field, with the decompiled function behind each field.

    python tools/bigfile.py info ARCHIVE                  header fields, counts, totals
    python tools/bigfile.py list ARCHIVE [--long]         one entry per line
    python tools/bigfile.py types ARCHIVE                 entries per extension and per leading magic
    python tools/bigfile.py verify ARCHIVE [--deep]       structural checks (--deep: unpack, check CRC-32)
    python tools/bigfile.py extract ARCHIVE OUTDIR [--filter GLOB] [--raw] [--follow]

list columns: offset of the entry (its 32-byte header), bytes reserved on disc, stored size, unpacked
size, size of the reference table, flags, key, path. Flags: S shortcut, N never packed (bit 1), B block
stream (LZO1X blocks), z packed as one LZO1X stream (stored size < unpacked size), - plain.

verify checks that the tables match the header, that keys are unique, that the header, the tables and
every entry lie inside the file without overlap and add up to its size, and that each entry is consistent
with its header. The file table stores a CRC-32 of the unpacked data for about half of the entries of
RS2.bbf; --deep unpacks every entry and checks those.

extract writes the unpacked data of every entry (--raw: the stored bytes) to OUTDIR/<path>; a reference
table goes to <path>.refs and a shortcut to <path>.lnk (the link text). --follow replaces a shortcut by
the file it points to, read from the shadow archive next to ARCHIVE. --filter takes a glob matched against
the path, the name and the 8-digit hex key. Keep OUTDIR under build/tmp/: no game data in the repository.

The archive is read in pieces (the file table, then one entry at a time); it is never loaded whole.
All fields are little-endian: the Wii code byte-swaps them when it loads them.
"""

from __future__ import annotations

import argparse
import fnmatch
import os
import struct
import sys
import zlib
from collections import Counter
from datetime import datetime, timedelta, timezone

MAGIC = 0x00454241            # "ABE\0" read as a little-endian word (BIG::b_Open)
HEADER_SIZE = 0x14D8          # BIG::ReadHeader reads this many bytes at offset 0
FILE_REC = 0xC8               # one file record of a file table block (BIG::ReadFatFiles)
DIR_REC = 0x64                # one directory record (observed in data, not read by the game)
ENTRY_HDR = 0x20              # BIG_tt_FileHeader_ in front of every entry (BIG::ReadFileHeader)
BLOCK_MAX = 0x3FFFC           # unpacked size of one block of a block stream (fn_8002C1A4)
NONE = 0xFFFFFFFF

F_SHORTCUT, F_NOPACK, F_BLOCKS = 1, 2, 4
CHUNK = 1 << 20


class FormatError(Exception):
    pass


def lzo1x_decompress(src: bytes, limit: int | None = None) -> bytearray:
    """LZO1X decompression, the scheme of the game's LZO1X_Decompress. Stops early once `limit`
    bytes are out (used to peek at the start of a file)."""
    out = bytearray()
    n = len(src)
    ip = 0
    state = 0                                   # literals copied by the previous instruction (4 = a run)
    try:
        if n and src[0] > 17:
            t = src[0] - 17
            out += src[1:1 + t]
            ip = 1 + t
            state = t if t < 4 else 4
        while ip < n and (limit is None or len(out) < limit):
            t = src[ip]
            ip += 1
            if t < 16:
                if state == 0:                  # literal run
                    if t == 0:
                        while src[ip] == 0:
                            t += 255
                            ip += 1
                        t += 15 + src[ip]
                        ip += 1
                    t += 3
                    out += src[ip:ip + t]
                    ip += t
                    state = 4
                    continue
                trail = t & 3
                dist = (t >> 2) + (src[ip] << 2) + (0x801 if state == 4 else 1)
                length = 3 if state == 4 else 2
                ip += 1
            elif t >= 64:
                trail = t & 3
                dist = ((t >> 2) & 7) + (src[ip] << 3) + 1
                length = (t >> 5) + 1
                ip += 1
            else:
                mask = 31 if t >= 32 else 7
                length = (t & mask) + 2
                if length == 2:
                    while src[ip] == 0:
                        length += 255
                        ip += 1
                    length += mask + src[ip]
                    ip += 1
                word = src[ip] | (src[ip + 1] << 8)
                ip += 2
                trail = word & 3
                if t >= 32:
                    dist = (word >> 2) + 1
                else:
                    dist = ((t & 8) << 11) + (word >> 2)
                    if dist == 0:               # end-of-stream marker (11 00 00)
                        break
                    dist += 0x4000
            start = len(out) - dist
            if start < 0:
                raise FormatError("LZO1X: match before the start of the output")
            if dist >= length:
                out += out[start:start + length]
            else:                               # overlapping match: repeat the last `dist` bytes
                out += (out[start:] * (length // dist + 1))[:length]
            if trail:
                out += src[ip:ip + trail]
                ip += trail
            state = trail
    except IndexError:
        raise FormatError("LZO1X: packed data ends in the middle of an instruction") from None
    return out


def cstr(raw: bytes) -> str:
    return raw.split(b"\0", 1)[0].decode("latin-1")


def filetime(value: int) -> str:
    """Windows FILETIME (100 ns ticks since 1601) as text."""
    if value == 0:
        return "-"
    try:
        stamp = datetime(1601, 1, 1, tzinfo=timezone.utc) + timedelta(microseconds=value // 10)
        return stamp.strftime("%Y-%m-%d %H:%M:%S")
    except OverflowError:
        return "?"


class Entry:
    """One file of the archive: its record in the file table plus the 32-byte header at `pos`."""

    def __init__(self, index: int, rec: bytes):
        self.index = index
        self.name = cstr(rec[:0x40])
        (self.dir, self.prev, self.alloc, self.time, self.key, pos_hi, pos_lo, self.word70,
         self.fat_usize, self.crc) = struct.unpack_from("<IIIQIIIH2xI8xI", rec, 0x50)
        self.has_data = pos_hi != NONE          # BIG::ReadFatFiles skips entries with hi == -1
        self.pos = (pos_hi << 32) | pos_lo if self.has_data else 0
        self.path = self.name
        self.stored = self.usize = self.refs = self.flags = 0

    def set_header(self, hdr: bytes) -> None:
        self.stored, self.usize, self.refs, self.flags = struct.unpack_from("<4I", hdr)

    @property
    def data_pos(self) -> int:
        return self.pos + ENTRY_HDR

    @property
    def packed(self) -> bool:
        """One LZO1X stream: BIG::b_ReadFilePriv unpacks when stored size < unpacked size."""
        return not self.flags & (F_SHORTCUT | F_BLOCKS) and self.stored < self.usize

    @property
    def flag_text(self) -> str:
        text = "".join(c for bit, c in ((F_SHORTCUT, "S"), (F_NOPACK, "N"), (F_BLOCKS, "B")) if self.flags & bit)
        if self.flags & ~7:
            text += "?"
        return text + ("z" if self.packed else "") or "-"

    @property
    def ext(self) -> str:
        return os.path.splitext(self.name)[1].lower() or "(none)"


class Archive:
    def __init__(self, path: str):
        self.path = path
        self.size = os.path.getsize(path)
        self.f = open(path, "rb")
        self.problems: list[str] = []           # oddities met while reading the tables
        head = self.read_at(0, 0x54)
        if len(head) < 0x54 or struct.unpack_from("<I", head)[0] != MAGIC:
            raise FormatError(f"{path}: not a BIG file (no 'ABE' magic)")
        (self.magic, self.version, self.word08, self.n_fat_blocks, self.n_dir_blocks, fat_hi, fat_lo,
         dir_hi, dir_lo, self.max_files, self.max_dirs, self.n_files, self.n_dirs, self.word34,
         self.word38, self.word3c, self.word40, self.config_key, self.word48, self.word4c,
         self.word50) = struct.unpack("<21I", head)
        self.fat_pos = (fat_hi << 32) | fat_lo
        self.dir_pos = (dir_hi << 32) | dir_lo
        self.label = cstr(self.read_at(0x1440, 0x40))        # build label, observed in data
        self.fat_blocks: list[tuple[int, int]] = []          # (position, capacity) of each block
        self.dir_blocks: list[tuple[int, int]] = []
        self.entries = self._read_files()
        self.dirs = self._read_dirs()
        self._read_entry_headers()
        self._set_paths()
        self.by_key = {e.key: e for e in self.entries if e.has_data}

    def read_at(self, pos: int, size: int) -> bytes:
        self.f.seek(pos)
        return self.f.read(size)

    def _blocks(self, pos: int, count: int, rec_size: int, total: int, table: list):
        """Walks a chain of table blocks as BIG::ReadFatFiles does: a 12-byte descriptor (capacity,
        position of the next block as two words) followed by `capacity` records."""
        left = total
        for _ in range(count):
            if pos + 12 > self.size:
                self.problems.append(f"table block at {pos:#x} is outside the file")
                return
            capacity, next_hi, next_lo = struct.unpack("<3I", self.read_at(pos, 12))
            table.append((pos, capacity))
            used = min(capacity, left)
            data = self.f.read(used * rec_size)
            if len(data) != used * rec_size:
                self.problems.append(f"table block at {pos:#x} is cut short")
                used = len(data) // rec_size
            for i in range(used):
                yield data[i * rec_size:(i + 1) * rec_size]
            left -= used
            pos = (next_hi << 32) | next_lo
        if left:
            self.problems.append(f"{left} table records missing ({total} announced)")

    def _read_files(self) -> list[Entry]:
        records = self._blocks(self.fat_pos, self.n_fat_blocks, FILE_REC, self.n_files, self.fat_blocks)
        return [Entry(i, rec) for i, rec in enumerate(records)]

    def _read_dirs(self) -> list[tuple[str, int]]:
        """(name, parent index) per directory. Observed in data; the game never reads this table."""
        if not 0 < self.dir_pos < self.size:
            return []
        records = self._blocks(self.dir_pos, self.n_dir_blocks, DIR_REC, self.n_dirs, self.dir_blocks)
        return [(cstr(rec[:0x40]), struct.unpack_from("<I", rec, 0x40)[0]) for rec in records]

    def _read_entry_headers(self) -> None:
        for e in sorted(self.entries, key=lambda e: e.pos):
            if e.has_data and e.pos + ENTRY_HDR <= self.size:
                e.set_header(self.read_at(e.pos, ENTRY_HDR))

    def _set_paths(self) -> None:
        for e in self.entries:
            parts, d = [e.name], e.dir
            while 0 < d < len(self.dirs) and len(parts) < 32:     # stop at Root (index 0)
                parts.append(self.dirs[d][0])
                d = self.dirs[d][1]
            e.path = "/".join(reversed(parts))

    # ---- entry contents ---------------------------------------------------------------------------

    def block_table(self, e: Entry) -> list[int]:
        """Packed size of every block of a block stream (fn_8002C038): a count, then the sizes."""
        count = struct.unpack("<I", self.read_at(e.data_pos, 4))[0]
        if 4 * (count + 1) > e.stored:
            raise FormatError(f"block table of {e.key:08x} is larger than the entry")
        return list(struct.unpack(f"<{count}I", self.f.read(4 * count)))

    def stored_chunks(self, e: Entry):
        self.f.seek(e.data_pos)
        left = e.stored
        while left:
            data = self.f.read(min(left, CHUNK))
            if not data:
                raise FormatError(f"entry {e.key:08x} runs past the end of the archive")
            left -= len(data)
            yield data

    def unpacked_chunks(self, e: Entry, limit: int | None = None):
        """The entry as the game sees it after unpacking (a shortcut gives its link text)."""
        if e.flags & F_SHORTCUT:
            data = self.read_at(e.data_pos, e.stored)
            if e.stored < 0x400:                                  # BIG::b_ReadFileShortcutPathPriv
                data = lzo1x_decompress(data)
            yield data.split(b"\0", 1)[0]
        elif e.flags & F_BLOCKS:
            sizes = self.block_table(e)
            pos = e.data_pos + 4 * (len(sizes) + 1)
            done = 0
            for size in sizes:
                data = self.read_at(pos, size)
                pos += size
                if size:                                          # 0 would be a stored block
                    data = lzo1x_decompress(data, limit)
                else:
                    data = self.f.read(min(BLOCK_MAX, e.data_pos + e.stored - pos))
                    pos += len(data)
                done += len(data)
                yield data
                if limit is not None and done >= limit:
                    return
        elif e.packed:
            yield lzo1x_decompress(self.read_at(e.data_pos, e.stored), limit)
        elif limit is not None:
            yield self.read_at(e.data_pos, min(limit, e.stored))
        else:
            yield from self.stored_chunks(e)

    def head(self, e: Entry, size: int) -> bytes:
        return b"".join(bytes(c) for c in self.unpacked_chunks(e, size))[:size]

    def link(self, e: Entry) -> str:
        return self.head(e, 0x400).decode("latin-1") if e.flags & F_SHORTCUT else ""

    def references(self, e: Entry) -> bytes:
        """The reference table that follows the data: 12-byte records (BIG::pt_RefsReadFileTmpWPos)."""
        return self.read_at(e.data_pos + e.stored, e.refs) if e.refs else b""

    def shadow_path(self, e: Entry) -> str | None:
        """Archive a shortcut points into: <base><.branch.ext>.bf next to this one (the game builds the
        name in BIG_S_P4::Shadow_u32_GetShadowBFIndex; the branch comes from the configuration, so any
        branch found on disc is accepted here)."""
        ext = os.path.splitext(self.link(e))[1].lower()
        folder = os.path.dirname(os.path.abspath(self.path))
        base = os.path.basename(self.path).split(".")[0].lower()
        for name in sorted(os.listdir(folder)):
            parts = name.lower().split(".")
            if len(parts) == 4 and parts[0] == base and "." + parts[2] == ext and parts[3] == "bf":
                return os.path.join(folder, name)
        return None


# ---- commands -------------------------------------------------------------------------------------

def cmd_info(arc: Archive, args) -> int:
    es = [e for e in arc.entries if e.has_data]
    alloc = sum(e.alloc for e in es)
    used = sum(ENTRY_HDR + e.stored + e.refs for e in es)
    print(f"archive            {arc.path}")
    print(f"size               {arc.size} bytes ({arc.size / 2**20:.1f} MiB)")
    print(f"magic / version    'ABE' / {arc.version}")
    print(f"word +0x08         {arc.word08}   (unknown; 2 x files + directories = "
          f"{2 * arc.n_files + arc.n_dirs})")
    print(f"file table         {arc.n_fat_blocks} block(s), first at {arc.fat_pos:#x}: "
          + ", ".join(f"{pos:#x} ({cap} records)" for pos, cap in arc.fat_blocks))
    print(f"directory table    {arc.n_dir_blocks} block(s), first at {arc.dir_pos:#x}: "
          + ", ".join(f"{pos:#x} ({cap} records)" for pos, cap in arc.dir_blocks))
    print(f"files              {arc.n_files} used of {arc.max_files}")
    print(f"directories        {arc.n_dirs} used of {arc.max_dirs}")
    print(f"words +0x34..+0x40 {arc.word34:#x} {arc.word38:#x} {arc.word3c:#x} {arc.word40:#x}   (unknown)")
    cfg = arc.by_key.get(arc.config_key)
    print(f"config key  +0x44  {arc.config_key:08x}" + (f"   -> {cfg.path}" if cfg else ""))
    print(f"words +0x48..+0x50 {arc.word48:#x} {arc.word4c:#x} {arc.word50:#x}   (unknown)")
    print(f"label +0x1440      {arc.label!r}")
    print(f"entries read       {len(arc.entries)} ({len(arc.entries) - len(es)} without data)")
    print(f"reserved on disc   {alloc} bytes")
    print(f"headers + data     {used} bytes ({alloc - used} bytes of slack inside the reservations)")
    print(f"stored data        {sum(e.stored for e in es)} bytes, reference tables "
          f"{sum(e.refs for e in es)} bytes")
    print(f"unpacked data      {sum(e.usize for e in es if not e.flags & F_SHORTCUT)} bytes "
          f"(shortcuts excluded)")
    kinds = Counter(e.flag_text for e in es)
    print("entries by flags   " + ", ".join(f"{k}: {v}" for k, v in sorted(kinds.items())))
    for line in arc.problems:
        print("problem            " + line)
    return 0


def cmd_list(arc: Archive, args) -> int:
    print("#   offset   reserved    stored  unpacked    refs flags      key  path")
    for e in arc.entries:
        if not e.has_data:
            print(f"         -         -         -         -       -     - {e.key:08x}  {e.path}")
            continue
        line = (f"{e.pos:10x} {e.alloc:9d} {e.stored:9d} {e.usize:9d} {e.refs:7d} {e.flag_text:>5} "
                f"{e.key:08x}  {e.path}")
        if args.long:
            line += f"  [#{e.index} dir {e.dir} word70 {e.word70:#x} crc {e.crc:08x} {filetime(e.time)}]"
            if e.flags & F_SHORTCUT:
                line += f" -> {arc.link(e)}"
        print(line)
    return 0


def magic_text(data: bytes) -> str:
    if not data:
        return "(empty)"
    data = data[:4]
    if all(0x20 <= c < 0x7F for c in data):
        return "'" + data.decode("ascii") + "'"
    return data.hex(" ")


def binary_pass(key: int) -> str | None:
    """Loading pass a "binarized" key belongs to: fn_8002BE1C turns the key of a world into
    (key | 0xFFF00000) with the top byte lowered per pass and bits 20-21 set per binarization level."""
    top, level = key >> 24, (key >> 20) & 15
    if top < 0xFA or level not in (0xD, 0xE, 0xF):
        return None
    return f"pass {0x100 - top if top != 0xFA else 7}, level {(2, 1, 3)[level - 0xD]}"


def cmd_types(arc: Archive, args) -> int:
    by_ext: Counter = Counter()
    by_magic: Counter = Counter()
    passes: dict[tuple, list[int]] = {}
    for e in arc.entries:
        if not e.has_data:
            continue
        by_ext[(e.ext, e.flag_text)] += 1
        binary = binary_pass(e.key)
        if e.flags & F_SHORTCUT:
            magic = "shortcut to " + os.path.splitext(arc.link(e))[1]
        elif binary or e.flags & F_BLOCKS:
            magic = "binary data, " + (binary or "key unchanged")
            group = passes.setdefault((f"{e.key >> 20:03x}xxxxx", magic, e.flag_text), [0, 0, 0])
            group[0] += 1
            group[1] += e.stored
            group[2] += e.usize
        elif e.usize == 0:
            magic = "(no data, references only)" if e.refs else "(empty)"
        else:
            magic = magic_text(arc.head(e, 4))
        by_magic[(e.ext, magic)] += 1
    print("entries per extension and flags")
    for (ext, flags), count in sorted(by_ext.items(), key=lambda kv: (-kv[1], kv[0])):
        print(f"{count:7d}  {ext:8} {flags}")
    print("\nentries per extension and leading bytes of the unpacked data")
    shown: Counter = Counter()
    for (ext, magic), count in sorted(by_magic.items(), key=lambda kv: (-kv[1], kv[0])):
        shown[ext] += 1
        if shown[ext] <= args.top:
            print(f"{count:7d}  {ext:8} {magic}")
    hidden = sum(max(0, n - args.top) for n in shown.values())
    if hidden:
        print(f"         ({hidden} rarer extension/magic pairs not shown, see --top)")
    if passes:
        print("\nbinary data entries per key prefix:  entries  stored bytes  unpacked bytes")
        for (prefix, what, flags), (count, stored, usize) in sorted(passes.items(), reverse=True):
            print(f"  {prefix}  {what:28} {flags:>2} {count:7d} {stored:13d} {usize:15d}")
    return 0


def check_entry(arc: Archive, e: Entry, deep: bool) -> list[str]:
    bad = []
    if e.pos < HEADER_SIZE or e.pos + e.alloc > arc.size:
        return [f"reservation {e.pos:#x}+{e.alloc:#x} is outside the file"]
    if ENTRY_HDR + e.stored + e.refs > e.alloc:
        bad.append("header + data + references exceed the reserved size")
    if e.flags & ~7:
        bad.append(f"unknown flag bits {e.flags:#x}")
    if e.refs % 12:
        bad.append("reference table size is not a multiple of 12")
    if e.usize != e.fat_usize:
        bad.append(f"unpacked size differs between header ({e.usize}) and file table ({e.fat_usize})")
    if e.stored > e.usize and not e.flags & F_SHORTCUT:
        bad.append("stored size is larger than the unpacked size")
    if e.flags & F_BLOCKS and not bad:
        sizes = arc.block_table(e)
        if 4 * (len(sizes) + 1) + sum(sizes) != e.stored:
            bad.append("block sizes do not add up to the stored size")
        if len(sizes) != -(-e.usize // BLOCK_MAX):
            bad.append("block count does not match the unpacked size")
    if e.flags & F_SHORTCUT and not bad and not arc.link(e).startswith("<$shadow$>/"):
        bad.append("shortcut text does not start with <$shadow$>/")
    if deep and not bad and not e.flags & F_SHORTCUT and (e.crc or e.packed or e.flags & F_BLOCKS):
        sizes, crc = [], 0
        try:
            for chunk in arc.unpacked_chunks(e):
                sizes.append(len(chunk))
                crc = zlib.crc32(chunk, crc)
        except FormatError as err:
            return [str(err)]
        if sum(sizes) != e.usize:
            bad.append(f"unpacks to {sum(sizes)} bytes, header says {e.usize}")
        if e.flags & F_BLOCKS and any(s != BLOCK_MAX for s in sizes[:-1]):
            bad.append("a block other than the last does not unpack to 0x3FFFC bytes")
        if e.crc and zlib.crc32(arc.references(e), crc) != e.crc:
            bad.append("CRC-32 of data + references differs from the file table")
    return bad


def cmd_verify(arc: Archive, args) -> int:
    errors = list(arc.problems)
    notes = []
    es = [e for e in arc.entries if e.has_data]
    if len(arc.entries) != arc.n_files:
        errors.append(f"{len(arc.entries)} file records read, header says {arc.n_files}")
    if arc.n_files > arc.max_files or sum(cap for _, cap in arc.fat_blocks) != arc.max_files:
        errors.append("file table capacity does not match the header")
    if arc.dirs and sum(cap for _, cap in arc.dir_blocks) != arc.max_dirs:
        errors.append("directory table capacity does not match the header")
    if len(arc.by_key) != len(es):
        errors.append(f"{len(es) - len(arc.by_key)} duplicate keys")
    if arc.config_key and arc.config_key not in arc.by_key:
        errors.append(f"config key {arc.config_key:08x} is not in the archive")
    if any(e.dir >= max(len(arc.dirs), 1) for e in arc.entries):
        errors.append("a file record names a directory that does not exist")

    # every region of the file: header, table blocks, entry reservations
    regions = [(0, HEADER_SIZE, "header")]
    regions += [(pos, 12 + cap * FILE_REC, "file table") for pos, cap in arc.fat_blocks]
    regions += [(pos, 12 + cap * DIR_REC, "directory table") for pos, cap in arc.dir_blocks]
    regions += [(e.pos, e.alloc, f"entry {e.key:08x}") for e in es]
    regions.sort()
    end, gaps, overlaps = 0, 0, 0
    for pos, size, what in regions:
        if pos < end:
            overlaps += 1
            if overlaps <= 10:
                errors.append(f"{what} at {pos:#x} overlaps the previous region (ends at {end:#x})")
        elif pos > end:
            gaps += pos - end
            notes.append(f"{pos - end} bytes not covered by any region at {end:#x}")
        end = max(end, pos + size)
    if end > arc.size:
        errors.append(f"regions end at {end:#x}, past the end of the file ({arc.size:#x})")
    elif end < arc.size:
        gaps += arc.size - end
        notes.append(f"{arc.size - end} bytes after the last region")

    bad_entries = 0
    for i, e in enumerate(sorted(es, key=lambda e: e.pos)):
        for msg in check_entry(arc, e, args.deep):
            bad_entries += 1
            if bad_entries <= 20:
                errors.append(f"entry {e.key:08x} ({e.path}): {msg}")
        if args.deep and i % 500 == 499:
            print(f"  ... {i + 1} of {len(es)} entries unpacked", file=sys.stderr)

    covered = sum(size for _, size, _ in regions)
    print(f"{arc.path}: {len(es)} entries, {len(regions)} regions, {covered} bytes covered of {arc.size}")
    print(f"  inside the file, no overlaps: {'yes' if not overlaps and end <= arc.size else 'NO'}")
    print(f"  regions add up to the file size: {'yes' if not gaps and covered == arc.size else 'NO'}")
    print(f"  unique keys: {len(arc.by_key)}; shortcuts: {sum(1 for e in es if e.flags & F_SHORTCUT)}; "
          f"block streams: {sum(1 for e in es if e.flags & F_BLOCKS)}; "
          f"single LZO1X streams: {sum(1 for e in es if e.packed)}")
    with_crc = sum(1 for e in es if e.crc)
    print(f"  checksums: {with_crc} entries carry a CRC-32 (file table +0x80, not read by the game)"
          + ("" if not with_crc else ", not checked (use --deep)" if not args.deep
             else ", see the errors" if bad_entries else ", all correct"))
    if args.deep and not bad_entries:
        print("  every packed entry unpacks to its announced size")
    for line in notes[:10]:
        print("  note: " + line)
    for line in errors:
        print("  ERROR: " + line)
    if bad_entries > 20:
        print(f"  ERROR: ... and {bad_entries - 20} more entry problems")
    print("verify: " + ("FAILED" if errors else "OK"))
    return 1 if errors else 0


def safe_path(outdir: str, path: str) -> str:
    parts = []
    for part in path.replace("\\", "/").split("/"):
        part = "".join(c if c.isalnum() or c in " ._-$()+,=@#[]{}~!&'" else "_" for c in part).strip(" .")
        if part:
            parts.append(part)
    return os.path.join(outdir, *(parts or ["_"]))


def write_entry(arc: Archive, e: Entry, target: str, raw: bool) -> int:
    os.makedirs(os.path.dirname(target), exist_ok=True)
    size = 0
    with open(target, "wb") as out:
        for chunk in arc.stored_chunks(e) if raw else arc.unpacked_chunks(e):
            out.write(chunk)
            size += len(chunk)
    if e.refs:
        with open(target + ".refs", "wb") as out:
            out.write(arc.references(e))
    return size


def cmd_extract(arc: Archive, args) -> int:
    pattern = args.filter
    shadows: dict[str, Archive] = {}
    seen: Counter = Counter()
    count = total = failed = 0
    for e in arc.entries:
        if not e.has_data:
            continue
        key = f"{e.key:08x}"
        if pattern and not any(fnmatch.fnmatch(s.lower(), pattern.lower()) for s in (e.path, e.name, key)):
            continue
        # names are not unique in the main archive (the game only uses keys): add the key on a clash
        target = safe_path(args.outdir, e.path)
        seen[target.lower()] += 1
        if seen[target.lower()] > 1:
            folder, name = os.path.split(target)
            target = os.path.join(folder, f"{key}_{name}")
        try:
            source, entry = arc, e
            if e.flags & F_SHORTCUT and args.follow and not args.raw:
                shadow = arc.shadow_path(e)
                if shadow and shadow not in shadows:
                    shadows[shadow] = Archive(shadow)
                entry = shadows[shadow].by_key.get(e.key) if shadow else None
                if entry is None:
                    raise FormatError("shortcut target not found in a shadow archive")
                source = shadows[shadow]
            elif e.flags & F_SHORTCUT and not args.raw:
                target += ".lnk"
            total += write_entry(source, entry, target, args.raw)
            count += 1
        except (FormatError, OSError) as err:
            failed += 1
            print(f"{key} {e.path}: {err}", file=sys.stderr)
        if count % 500 == 0 and count:
            print(f"  ... {count} entries, {total / 2**20:.0f} MiB", file=sys.stderr)
    print(f"extracted {count} entries ({total} bytes) to {args.outdir}" + (f", {failed} failed" if failed else ""))
    return 1 if failed else 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Red Steel 2 BIG file (ABE) archive tool",
                                     epilog="see docs/FILE_FORMATS.md")
    sub = parser.add_subparsers(dest="command", required=True)
    p = sub.add_parser("info", help="header fields, counts, totals")
    p.add_argument("archive")
    p.set_defaults(func=cmd_info)
    p = sub.add_parser("list", help="one entry per line")
    p.add_argument("archive")
    p.add_argument("--long", action="store_true", help="add table index, directory, time, shortcut target")
    p.set_defaults(func=cmd_list)
    p = sub.add_parser("types", help="entries per extension and per leading magic")
    p.add_argument("archive")
    p.add_argument("--top", type=int, default=3, help="magic values shown per extension (default 3)")
    p.set_defaults(func=cmd_types)
    p = sub.add_parser("verify", help="structural checks")
    p.add_argument("archive")
    p.add_argument("--deep", action="store_true", help="also unpack the entries: check sizes and CRC-32")
    p.set_defaults(func=cmd_verify)
    p = sub.add_parser("extract", help="write the entries to a folder")
    p.add_argument("archive")
    p.add_argument("outdir")
    p.add_argument("--filter", metavar="GLOB", help="only entries whose path, name or hex key matches")
    p.add_argument("--raw", action="store_true", help="write the stored bytes, do not unpack")
    p.add_argument("--follow", action="store_true", help="replace shortcuts by the file in the shadow archive")
    p.set_defaults(func=cmd_extract)
    args = parser.parse_args(argv)
    for stream in (sys.stdout, sys.stderr):
        stream.reconfigure(errors="replace")
    try:
        return args.func(Archive(args.archive), args)
    except FormatError as err:
        print(f"error: {err}", file=sys.stderr)
        return 2
    except BrokenPipeError:
        return 0
    except OSError as err:
        # Windows reports a closed pipe (`... | head`) as EINVAL on the write, not as BrokenPipeError.
        if err.errno == 22 and err.filename is None:
            return 0
        raise


if __name__ == "__main__":
    sys.exit(main())
