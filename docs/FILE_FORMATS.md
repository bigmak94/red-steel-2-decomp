# Game archives ("BIG files") and the file layer

First step of GitHub issue #14 (host file layer and data loading for the port): the container format of the
three archives on the disc, how the engine finds and reads a file in them, how the low-level disc reader
works, and what is inside. `tools/bigfile.py` implements everything described here (list, check, extract).

Conventions used below:

- **code**: the statement comes from the decompiled function named beside it, given as `function`
  (`src/LyN/...cpp:line`). Line numbers are those of commit `7caf992`. `fn_XXXXXXXX` is a function that has no
  name yet; names quoted as "R4" come from the symbols of Rabbids: Travel in Time (same engine), see
  `docs/LYN_SYMBOLS_FROM_R4.md`.
- **observed in data**: the statement was read from the archives with `tools/bigfile.py`; no code that uses the
  field was found.
- **unknown**: nobody knows yet.

## 1. Summary

- The disc has three archives, all in the **same container format** (magic `ABE`, version 4): `RS2.bbf`
  (756 MiB, the main archive: 9,197 entries), `RS2.wii.sns.BF` (576 MiB, 2,126 sounds) and `RS2.$hd$.bik.BF`
  (1.22 GiB, 116 Bink videos). The last two are *shadow archives*: the main archive holds a 1 KiB *shortcut*
  entry for every sound and video, and the data is in the shadow archive under the same key (section 5.5).
- **Every multi-byte field of the container is little-endian**, and so is the game data read through the
  engine's stream helpers. The Wii code byte-swaps each value as it loads it (`lwbrx`/`lhbrx`). A little-endian
  host can drop those swaps (section 2).
- A file is found by a **32-bit key**, never by name: the file table gives key -> position, the engine sorts
  it once and uses a binary search. Names exist in the table but the engine frees them right after opening.
- Compression is **LZO1X**, in two shapes: a whole entry as one stream, or a *block stream* (a table of
  block sizes, then blocks that unpack to 0x3FFFC bytes each). Shadow archive entries are stored plain.
- The disc reader is synchronous: it starts a DVD read and **spins on `DVDGetCommandBlockStatus`**, calling an
  idle callback, until the read is done. Small reads go through a 64 KiB read-ahead buffer per open file
  (section 6). This is the part the port must replace.

## 2. Byte order

The header, the file table, the entry headers, the reference tables and the block tables are little-endian.
Evidence in code: `BIG::ReadHeader` (`src/LyN/IO/IO_8002AA48.cpp:410`) reads 0x14D8 bytes and passes every word
through `lwbrx`; `BIG::ReadFatFiles` (`src/LyN/IO/IO_8002B8B0.cpp:186`), `BIG_Endns` (`IO_8002B8B0.cpp:265`),
`BIG::pt_RefsReadFileTmpWPos` (`src/LyN/CFG/CFG_8002E0D0.cpp:167`) and `fn_8002C038` (`IO_8002B8B0.cpp:355`) do
the same for their structures. The magic test is `word == 0x00454241` after the swap, that is the bytes
`41 42 45 00` ("ABE") on disc (`BIG::b_Open`, `IO_8002AA48.cpp:292`).

A 64-bit position (`i64_`) is stored as **two 32-bit words, high word first, each little-endian**:
`STD_Endns(i64_)` (`IO_8002B8B0.cpp:165`) swaps the two words separately and does not exchange them. The game
only ever uses the low word (the DVD layer works with 32-bit offsets), and the high word is 0 in all three
archives, or 0xFFFFFFFF for "none".

Game data: the typed readers `Priv_Readi16` (`IO_8002B8B0.cpp:647`), `fn_8002CC1C` (u16), `fn_8002CCDC` (u32),
`fn_8002CD98` (i32), `fn_8002CE54` (float) and everything built on them (vectors, matrices, arrays, references;
`src/LyN/IO/IO_8002CC1C.cpp:18` to `:365`) fetch the bytes and return them through `lhbrx`/`lwbrx`. So a value
read with these helpers is little-endian in the archive. What these helpers cannot tell is the byte order
*inside* a block that a loader copies as raw bytes (`fn_8002D81C`, `IO_8002CC1C.cpp:266`, and `fn_8002D720`,
`:246`, which reverses each word twice and therefore also copies bytes unchanged). Such blocks hold data in
the console's own formats (textures, vertex data, animation tracks, ADPCM sound) and each loader has to be
checked on its own; section 7 lists the candidates.

## 3. Container format

### 3.1 Layout of an archive

| Region | Position | Size |
|---|---|---|
| Header | 0 | 0x14D8 |
| File table block 1 | header `+0x14` (0x14D8 in all three archives) | 12 + capacity x 0xC8 |
| Directory table block | header `+0x1C` (right after file table block 1) | 12 + capacity x 0x64 |
| Entries | from the end of the directory table | one reservation per file, back to back |
| Further file table blocks | where the previous block's descriptor points | 12 + capacity x 0xC8 |

Observed in data: these regions cover each archive exactly, with no gap and no overlap (`bigfile.py verify`).
In `RS2.wii.sns.BF` a second file table block (10,000 records) sits between two entries, at 0x1EB70A70.

### 3.2 Header (0x14D8 bytes)

Read by `BIG::ReadHeader` (`IO_8002AA48.cpp:410`) into the `BIG` object at `+0x40C`, so a header offset `X` is
the object field `+0x40C + X`. The function byte-swaps the fields up to `+0x50` and nothing after.

| Offset | Size | Type | Meaning | Source |
|---|---|---|---|---|
| 0x00 | 4 | u32 | Magic 0x00454241, bytes `ABE\0` | code: `BIG::b_Open` rejects anything else ("This is not a valid bigfile") |
| 0x04 | 4 | u32 | Format version, 4 | observed in data; only swapped by the code |
| 0x08 | 4 | u32 | Equals 2 x files + directories in all three archives; meaning unknown | observed in data |
| 0x0C | 4 | u32 | Number of file table blocks (1, 2, 1) | code: loop bound of `BIG::ReadFatFiles`; size of the descriptor array in `b_Open` |
| 0x10 | 4 | u32 | Number of directory table blocks (1) | code: `b_Open` allocates 12 bytes per block; never filled |
| 0x14 | 8 | i64 | Position of the first file table block | code: `BIG::ReadFatFiles` starts there |
| 0x1C | 8 | i64 | Position of the first directory table block | observed in data; only swapped by the code |
| 0x24 | 4 | u32 | Capacity of the file table (9197, 11000, 1000) | code: `b_Open` sizes the key table and the name table with it |
| 0x28 | 4 | u32 | Capacity of the directory table (1, 1000, 1000) | observed in data |
| 0x2C | 4 | u32 | Number of files (9197, 2126, 116) | code: `BIG::ReadFatFiles` reads this many records |
| 0x30 | 4 | u32 | Number of directories (1, 602, 105) | observed in data |
| 0x34 | 8 | 2 x u32 | 0xFFFFFFFF, 0xFFFFFFFF | unknown (free-list heads in the Jade ancestor of the format; not verified) |
| 0x3C | 8 | i64 | 0xFFFFFFFF, 0 | unknown |
| 0x44 | 4 | u32 | Key of the configuration text (`default.cfg`, key 06302F6A); 0 in the shadow archives | code: `CFG_Load(archive, archive+0x450)` in `main` (`src/LyN/main/main_800068C0.cpp:460`) |
| 0x48 | 8 | 2 x u32 | 0 | unknown |
| 0x50 | 4 | u32 | 7 in `RS2.bbf`, 0 in the shadow archives | unknown |
| 0x54 | 0x13EC | | 0 | not swapped, not used by the code |
| 0x1440 | 0x98 | char[] | Build label text in `RS2.bbf`, zeros in the shadow archives | observed in data |

### 3.3 Table block descriptor (12 bytes)

`BIG_tt_FatDesc_`, read by `BIG::ReadFatFiles` (`IO_8002B8B0.cpp:186`). The directory table block starts with the
same 12 bytes (observed in data).

| Offset | Size | Type | Meaning |
|---|---|---|---|
| 0x00 | 4 | u32 | Capacity of the block in records. The records follow the descriptor directly. |
| 0x04 | 8 | i64 | Position of the next block. In the last block the high word is 0xFFFFFFFF and the low word is filler. |

The code reads `min(capacity, files still to read)` records from each block, 0x200 records per read, and stops
after the number of blocks given in the header. Unused records of a block are filler.

### 3.4 File record (0xC8 bytes)

`BIG_tt_DiskFile_` (`IO_8002B8B0.cpp:42`). `BIG::ReadFatFiles` copies four fields into a 0x54-byte in-memory
record and ignores the rest. Uninitialised bytes on disc are 0xAA.

| Offset | Size | Type | Meaning | Source |
|---|---|---|---|---|
| 0x00 | 0x40 | char[] | File name, NUL-terminated. The original name in `RS2.bbf` (`default.cfg`), the key in hex in the shadow archives (`623006bd.sns`). Not unique in `RS2.bbf`. | code: copied with `strncpy(.., 0x40)` |
| 0x40 | 0x10 | char[] | Empty string | observed in data |
| 0x50 | 4 | u32 | Index of the directory that holds the file (0 = Root) | observed in data |
| 0x54 | 4 | u32 | Index of the previous file of the same directory, 0xFFFFFFFF for the first | observed in data |
| 0x58 | 4 | u32 | Bytes reserved on disc for the entry, from the entry header to the next entry | code: copied (in-memory `+0x40`); no reader of the copy found |
| 0x5C | 8 | u64 | Time stamp, Windows FILETIME (dates from 2009-12 to 2010-01) | observed in data |
| 0x64 | 4 | u32 | **Key** | code: copied; inserted in the key table |
| 0x68 | 8 | i64 | **Position** of the entry header. High word 0xFFFFFFFF = record without data, not inserted in the key table (none in these archives). | code |
| 0x70 | 2 | u16 | 0x0A00 on binary data entries, 0x0200 on 11 script entries, else 0 | code: copied (in-memory `+0x50`); meaning unknown |
| 0x72 | 2 | | 0 | observed in data |
| 0x74 | 4 | u32 | Unpacked size, same value as the entry header `+0x04` | observed in data |
| 0x78 | 2 | u16 | 1 on the shortcuts of `RS2.bbf`, else 0 | observed in data; meaning unknown |
| 0x7A | 2 | u16 | 1 or 2 on binary data entries, else filler plus a small number (0xAAAB, 0xAAAC, ...) | unknown |
| 0x7C | 4 | u32 | Non-zero exactly where the CRC is non-zero | unknown |
| 0x80 | 4 | u32 | **CRC-32** (the zlib polynomial) of the unpacked data followed by the reference table; 0 = none (shortcuts, most binary data entries, everything in the shadow archives) | observed in data: correct for all 4,952 entries that carry one |
| 0x84 | 4 | u32 | Small number (0 to 154) | unknown |
| 0x88 | 0x40 | | Filler | |

### 3.5 Directory record (0x64 bytes)

Observed in data only: the game allocates the descriptor array for this table and never reads it
(`BIG::b_Open`, `BIG::DestroyFat`, `IO_8002AA48.cpp:327`). `RS2.bbf` has the single directory `Root`. The
shadow archives have two levels named after the first and the last byte of the key in hex: the entry with key
623006BD is `62/bd/623006bd.sns`. `bigfile.py` uses the table only to print and create these paths.

| Offset | Size | Type | Meaning (observed in data) |
|---|---|---|---|
| 0x00 | 0x40 | char[] | Directory name |
| 0x40 | 4 | u32 | Parent directory, 0xFFFFFFFF for Root |
| 0x44 | 4 | u32 | Last sub-directory, 0xFFFFFFFF if none |
| 0x48 | 4 | u32 | Previous directory under the same parent, 0xFFFFFFFF for the first |
| 0x4C | 4 | u32 | Last file of the directory (the files chain backwards through file record `+0x54`) |
| 0x50 | 4 | u32 | 0x100 for Root of the sound archive, else 0; unknown |
| 0x54 | 0x10 | | Filler |

### 3.6 Entry header (0x20 bytes)

`BIG_tt_FileHeader_`, at the position given by the file record. Read by `BIG::ReadFileHeader`
(`IO_8002B8B0.cpp:256`) and byte-swapped by `BIG_Endns` (`IO_8002B8B0.cpp:265`).

| Offset | Size | Type | Meaning | Source |
|---|---|---|---|---|
| 0x00 | 4 | u32 | Stored size of the data that follows the header | code: `BIG::b_ReadFilePriv` reads this many bytes |
| 0x04 | 4 | u32 | Unpacked size. For a shortcut: size of the target file. | code: size of the destination buffer (`fn_8002ACD8`, `IO_8002AA48.cpp:187`) |
| 0x08 | 4 | u32 | Size in bytes of the reference table that follows the data (12-byte records) | code: `b_ReadFilePriv`, `BIG::RefsReadFileHeaderAsync` (`CFG_8002E0D0.cpp:238`) |
| 0x0C | 4 | u32 | Flags, see below | code |
| 0x10 | 4 | u32 | Filler, 0 or 0xC4 | unknown; swapped only |
| 0x14 | 8 | i64 | Filler | unknown; swapped only |
| 0x1C | 4 | u32 | Filler. The code uses it as a file table index in one error message (`BIG::b_ReadFileShortcutPathPriv`). | unknown |

Flags:

| Bit | Meaning | Source |
|---|---|---|
| 0 (1) | Shortcut: the data is the path of the real file, 0x400 bytes, see 5.5 | code: `BIG_S_P4::b_ReadFilePriv` (`src/LyN/TIME/time_8003DF10.cpp:155`), `BIG_S_P4::b_OpenDynAccess` (`:234`) |
| 1 (2) | Set on every shortcut, on the plain binary data entries (`.bin`), on three small `.cfg` entries and on everything in the shadow archives. All entries with this bit are stored unpacked. Probably "never pack". | observed in data; no test of the bit found |
| 2 (4) | Block stream, see 3.7 | code: `fn_8002C4E8` (`IO_8002B8B0.cpp:466`) |

The reservation of an entry (file record `+0x58`) is often larger than header + data + references (in
`RS2.bbf` it is never below 0xA0 bytes); the rest is zero bytes: 252 MB in `RS2.bbf`, none in the shadow
archives. Observed in data.

### 3.7 Entry data

After the header come `stored size` bytes of data, then the reference table.

| Case | Test | Data | Source |
|---|---|---|---|
| Plain | stored size = unpacked size | The file | code: `b_ReadFilePriv` reads straight into the caller's buffer |
| One LZO1X stream | stored size < unpacked size, flag 4 clear | One LZO1X stream, ends with the usual `11 00 00` | code: `b_ReadFilePriv` reads the stored bytes into a temporary block and calls `LZO1X_Decompress` (`src/LyN/SAV/SAV_8001B800.cpp:176`) |
| Block stream | flag 4 | u32 block count `n`, `n` x u32 packed size, then the `n` packed blocks. Every block is an LZO1X stream that unpacks to 0x3FFFC bytes, the last one to the rest. | code: `fn_8002C038` (table), `fn_8002C1A4` (`IO_8002B8B0.cpp:396`) |
| Shortcut | flag 1 | A NUL-terminated path in a 0x400-byte field | code: `BIG::b_ReadFileShortcutPathPriv` (`IO_8002AA48.cpp:146`) |

Notes from code: `fn_8002C1A4` treats a block whose table entry is 0 as stored, not packed (none in the data).
A shortcut whose stored size is below 0x400 is taken as LZO1X-packed and reported as error ERR1220 (none in the
data). The game's `LZO1X_Decompress` is the standard LZO1X decoder; `bigfile.py verify --deep` unpacks all
2,269 packed entries of `RS2.bbf` to exactly their announced sizes and the 4,952 stored CRCs agree.

### 3.8 Reference table

`reference size / 12` records of three u32 (`BIG::pt_RefsReadFileTmpWPos`, `CFG_8002E0D0.cpp:167`, swaps three
words per record). Word 0 is the key of a file this file depends on (used as a key by the world loader,
`src/LyN/WOR/WOR_80074424.cpp:417`). Words 1 and 2 are unknown (observed in data: word 1 is 0 in 10,597 of the
10,600 records of `RS2.bbf`; word 2 is 0, 1, 2 or 3, rarely -1 or -2). The world list and group entries
(`.wol`, `.wog`) consist of little else: a few data bytes or none, and a reference table.

## 4. Opening an archive

1. `main` runs the command line `/cfg-targetWII rs2.bbf` (`main_800068C0.cpp:380`), then calls
   `BIG::b_Open(name, 0, 0)` on the global archive object (`main_800068C0.cpp:455`). Three classes are
   involved (the vtable `lbl_80449B18` lists them): `BIG` is the format, `BIG_S` adds the file wrappers
   (`b_IOOpenBigFile`, `b_IOReadBigFile`, ..., `src/LyN/CFG/CFG_8002E0D0.cpp:284`) and `BIG_S_P4` adds shortcuts,
   shadow archives and direct access.
2. `BIG::b_Open` (`IO_8002AA48.cpp:292`) opens the file, reads the header, checks the magic, allocates the key
   table (`TOOsarray`, 12-byte elements: key + position) and the name table (0x54 bytes per file), calls
   `BIG::ReadFatFiles`, then **frees the name table at once** (`BIG::DestroyFat`). After this point the engine
   knows files only by key.
3. `BIG::ReadFatFiles` appends every record with data to the key table through `fn_8002B620`
   (`IO_8002AA48.cpp:389`) in "fast mode" and sorts the table by key when it is done
   (`TOOsarray::SetFastMode`, `src/LyN/IO/IO_80025CDC.cpp:75`).
4. `CFG_Load` (`src/LyN/CFG/CFG_8002EAA4.cpp:228`) reads the configuration text whose key is in the header and
   builds the variable table and the shadow table from it (`CFG_GenerateVariableTable`,
   `src/LyN/CFG/CFG_8002FD70.cpp:204`; `CFG_GenerateShadowTable`, `:542`).

Each thread that reads the archive gets its own file handle and temporary buffers: five slots per archive
(`BIG::InitBigAccessStructs`, `IO_8002AA48.cpp:252`; `BIG::RegisterThreadInit`,
`src/LyN/TIME/time_8003EF90.cpp:291` and `:306`; slot lookup `fn_8003F5BC`, `:336`, virtual slot 0x78).

## 5. Finding and reading a file

### 5.1 Key lookup

`fn_8002B628(archive, key)` (`IO_8002AA48.cpp:393`) returns the position of the entry header, or
(0xFFFFFFFF, 0xFFFFFFFF) when the key is not in the archive. It is a binary search over the sorted key table
(`fn_80025A9C` -> `fn_800258C8`, `src/LyN/IO/IO_80025230.cpp:292` and `:215`). There is no hash and no name
lookup.

### 5.2 Whole-file read

`fn_8002ACD8` (R4: `BIG::p_ReadFileTmpWPos`, `IO_8002AA48.cpp:187`) is the common path:
`ReadFileHeader(position)`, take the unpacked size, get a buffer of that size + 1 (a heap block, or the
thread's shared temporary buffer, which grows in steps through `BIG::b_RequestTmpBuf`, `:357`), call the virtual
`b_ReadFilePriv(header, buffer, 0)` and append a 0 byte. `BIG_S_P4::b_ReadFilePriv`
(`time_8003DF10.cpp:155`) then does one of four things: follow a shortcut (5.5), skip the data (no buffer),
read + unpack (stored < unpacked), or read plain. If a second buffer is given it reads the reference table
into it. All of this is synchronous.

### 5.3 References and the load queue

A loader does not read a file it depends on by itself: it queues the key with `fn_800312A4` (R4:
`LOA_MakeFileRef`, `CFG_8002FD70.cpp:756`), a ring of 5,000 requests of 0x18 bytes (key, where to store the
result, the callback that builds the object). `LOA_Resolve` (`CFG_8002FD70.cpp:781`) drains the ring: a key
that is already loaded is found in a hash table (`LOA_pt_KeySearchAddress`) and only gains a reference; else
the callback loads it and `LOA_AddAddress` records key -> address. `fn_8003101C` (R4: `LOA_p_LoadRef`,
`CFG_8002FD70.cpp:686`) reads the reference table or the data of one key. `LOA_Resolve` calls `BIG_Throttle`
after every request.

### 5.4 Binary data ("binarized" worlds)

The retail game does not load the thousands of small files one by one. For every world the archive holds
pre-built streams, one per loading pass, and the loaders read their values from the stream in order.

**Keys.** `fn_8002BE1C(key, level, pass)` (`IO_8002B8B0.cpp:304`) makes the key of a stream:
`key | 0xFFF00000`, with the top byte lowered to FF, FE, FD, FC, FB or FA for pass 1, 2, 3, 4, 5 or 7 and
bits 20-21 cleared according to the level (level 3, the retail value of `lbl_8054D12C`, clears nothing). Pass 6
keeps the key unchanged. Example: world 2930230D, pass 5 -> entry FBF0230D. The passes are opened by the world
loader in `src/LyN/WOR/WOR_80074424.cpp`: 1 world data (`:257`), 2 textures (`:302`), 3 sound library (`:324`),
4 text (`:385`), 6 files named by a reference table (`:417`). The caller of passes 5 and 7 was not looked up.

**Opening.** `fn_8002C4E8(archive, key, pass)` (`IO_8002B8B0.cpp:466`) looks the stream key up; if it exists it
opens a direct access on it (5.6), allocates a 0x40000-byte window (`lbl_8054D0E8`) and fills it: for a block
stream (flag 4) through `fn_8002C1A4`, which keeps a second 0x40000-byte buffer of packed bytes and unpacks one
block at a time; for a plain stream by reading the bytes. It then sets the reader mode `lbl_8054DC34` to the
level, which `BIG_b_IsBinaryData` (`:296`) reports. `fn_8002C690` (`:506`) closes the stream. If the stream key
does not exist the mode stays 0 and the loaders read the separate files instead; the retail archive has the
streams.

**Reading.** In binary mode every typed read goes to `fn_8002CA14` (`IO_8002B8B0.cpp:672`), which copies 1, 2
or 4 bytes from the window; `fn_8002C710` (`:531`) refills the window when a read would cross its end (the
unread tail moves to the front, the next block or the next bytes are appended) and calls the throttle callback
each time another 0x4000 bytes have been consumed; `fn_8002C82C` (`:563`) skips bytes. With mode 0 the same
helpers read from a memory cursor instead. Each helper takes a field class: a class 1 field exists only up to
level 1 and a class 3 field does not exist at level 3, so at level 3 both return 0 without reading
(`fn_8002C964`, `IO_8002B8B0.cpp:599`). The port must keep this rule or the stream goes out of step.

**Records.** Inside a stream `LOA_Resolve` expects, for each queued key, a u32 key and a u32 size, followed
by `size` bytes that the object's callback consumes; a record with another key is skipped by its size
(`CFG_8002FD70.cpp:801` to `:816`). Observed in data: a pass 1 stream starts with the record of the world
itself; pass 2, 3 and 4 streams start with a count before the first key. The layout of the payloads belongs
to the individual loaders and is not documented here.

### 5.5 Shortcuts and shadow archives

A shortcut entry (flag 1) holds a path such as `<$shadow$>/88/d6/88301ad6.$hd$.sns`: two directories made
of the first and last byte of the key, then key, a branch placeholder and the type.

- `BIG_S_P4::Shadow_TranslateLink` (`time_8003EF90.cpp:196`) takes the type (text after the last dot), finds
  its shadow definition and rebuilds the path with the current branch of that type through
  `BIG_S_P4::Shadow_GetLink` (`time_8003DF10.cpp:530`, format `<$shadow$>/%02x/%02x/%08x.%s.%s`). The
  definitions come from the configuration text: `BIG_ShadowList` names the types and
  `BIG_ShadowBranchList[type]` / `BIG_ShadowBranchCurr[type]` the branches (`CFG_GenerateShadowTable`).
  Observed in data: the branch of `sns` is `wii` and the branch of `bik` is `$hd$`.
- `BIG_S_P4::Shadow_u32_GetShadowBFIndex` (`time_8003EF90.cpp:174`) builds the archive name: the main archive's
  name up to its last dot + the path from its first dot + `.bf`, here `rs2.wii.sns.bf` and `rs2.$hd$.bik.bf`
  (the disc file system ignores case). It returns the already open shadow archive of that name or opens it
  (`Shadow_u32_OpenShadowBF`, `:153`; at most 50 per main archive).
- The file is then looked up in the shadow archive **by the same key** and read from there
  (`BIG_S_P4::b_OpenDynAccess`, `time_8003DF10.cpp:234`). The whole-file route `Shadow_b_ReadFile` (`:452`)
  takes the key from the path instead: the hex digits of the file name (`Shadow_h_GetKeyFromLink`, `:515`).

`BIG_S_P4::ReadFileHeader` (`time_8003DF10.cpp:199`) corrects the unpacked size of a shortcut from the target.
A second route turns a `<$shadow$>` path into a loose file path (`fn_800302C8`, R4: `CFG_pz_TranslatePath`,
`CFG_8002FD70.cpp:339`, with `<$shadow$>` = project path + `/LyNshadow`); it is used when a file is opened by
path (`BIG_S::b_ReadFileShortcutPriv`, `CFG_8002E0D0.cpp:341`). No such loose files are on the retail disc.

### 5.6 Direct access (streams of sound, video and binary data)

`BIG_S_P4::b_OpenDynAccess(access, key, ..)` (`time_8003DF10.cpp:234`) fills a 0x18-byte `BIG_tt_DynAccess`:
position of the data (entry position + 0x20), flags, shadow archive index or 0xFFFFFFFF, stored size, unpacked
size. Reads then name an offset inside the entry:

| Function | Line | Behaviour |
|---|---|---|
| `fn_8003E5D8` (virtual slot 0x5C) | `time_8003DF10.cpp:307` | Synchronous: seek + `b_IOReadBigFile` |
| `fn_8003E900` (slot 0x60, R4: `b_ReadDynAccessAsyncNoWait`) | `:393` | Seek + `fn_8003D6D8`: the calling thread sleeps on a semaphore until the DVD read is done |
| `fn_8003EA24` (slot 0x64) | `:409` | Seek + `fn_8003DA60`: returns at once, callback on completion |
| `BIG_S_P4::SeekDynAccess`, `ChangePrioDynAccess`, `CancelDynAccessAsyncNoWait` | `:432`, `:386`, `:425` | Seek; set the DVD queue priority; wait for the command block to finish |

Each of the three read functions first offers the read to the NAND preloading cache (`fn_80066734`,
`fn_800668C0`, `fn_80066990`, `src/LyN/file/file_800666C4.cpp:151`, `:195`, `:221`): the `LOA_NANDPreloading`
class in `src/LyN/file/` can copy entries to the console's NAND memory ahead of time and serve them from
there. Only when that declines is the archive read. A port can make these three calls return 0.

## 6. The low-level reader (STD IO over DVD)

Source: `src/LyN/TIME/time_8003CE48.cpp` and `time_8003D8B0.cpp` (the files are named after the neighbouring
TIME code; the functions are the STD file layer). SDK names are those of `docs/MAIN_DOL_LIBS_MAP.md`.

### 6.1 The file object

One 0x68-byte object per open handle (`TIME_Stream` in the source, R4: `WiiFileInfo`):

| Offset | Field | Meaning |
|---|---|---|
| 0x00 | `buf` | Read-ahead buffer, 0x10000 bytes (64 KiB), 32-byte aligned |
| 0x04 | `queue` | The SDK `DVDFileInfo` (0x3C bytes; its command block is at its start) |
| 0x38 | `f38` | File length (the `length` field of the `DVDFileInfo`) |
| 0x40, 0x44 | `segStart`, `segLen` | File offset and length of the data now in the buffer |
| 0x48 | `avail` | Bytes of the buffer not yet handed out |
| 0x4C | `pos` | Current file position (32 bits) |
| 0x50 | `handle` | DVD entry number |
| 0x54 | `bufSize` | 0x10000; `fn_8003CFAC` (R4: `STD_b_IOSetFileCacheSize`, `time_8003CE48.cpp:133`) changes it |
| 0x5C | `mode` | DVD queue priority, 2 by default (`fn_8003CF90`, `:122`) |
| 0x60, 0x64 | `callback`, `prev` | Completion callback of the read in flight |

`fn_8003D1B4` (R4: `STD_h_IOOpenReadFile`, `time_8003CE48.cpp:202`) translates the path
(`fn_800302C8`), turns `\` into `/`, collapses `//`, calls `DVDConvertPathToEntrynum` and `DVDFastOpen`, and
allocates the object and its buffer. `fn_8003D370` (`:401`) closes it. Seek is `fn_8003DD08`
(`time_8003D8B0.cpp:201`; mode 1 = from the start, 2 = from the end, 4 = relative) and only changes `pos` and
`avail`. `fn_8003DDA4` (`:220`) returns the length. Writing, locking and time stamps are stubs that return 0.

### 6.2 `STD_b_IOReadFile` (`fn_8003D550`, `time_8003CE48.cpp:289`)

`long STD_b_IOReadFile(int handle, void* dst, unsigned long size)`; always returns 1. Two paths:

- **Direct**: if `dst`, `size` and `pos` are all multiples of 32 and `size` is larger than the buffer, it
  queues one `DVDReadAsyncPrio(dst, size, pos)` straight into the caller's memory and advances `pos`.
- **Cached**: otherwise it first hands out what is left in the buffer (`fn_8003D4C0`, `:275`). While bytes are
  still missing it refills: the read size is the missing count + 0x2000 of read-ahead, rounded up to 32 and
  capped at the buffer size (or the whole file, rounded up to 32, when the file is smaller); the read starts at
  `pos` rounded down to 4, pulled back so that it does not run past the end of the file; the data is placed
  so that it **ends at the end of the buffer** (`fn_8003D088`, `:174`), and `avail` is recomputed
  (`fn_8003D04C`, `:158`). The buffer is therefore a single window that is refilled, not a ring with wrap-around.

Both paths wait the same way:

```c
while (DVDGetCommandBlockStatus(&file->queue))
    lbl_8054DCE0();          /* idle callback */
```

`DVDGetCommandBlockStatus` returns 0 when the command has ended. The loop never sleeps and never yields: the
thread that asked for the data burns the CPU and runs the idle callback as fast as it can. There is no error
path: a failed read never ends the loop by itself (the SDK's disc error screens take over).

### 6.3 The idle callback and the one-second alarm

- `lbl_8054DCE0` is set with `fn_8003DDE0` (`time_8003D8B0.cpp:242`), which returns the previous callback.
  `main` installs `fn_800066B8` (`main_800068C0.cpp:345`; `src/LyN/TIME/time_800065A0.cpp:75`): when more than
  250 ms have passed since it last acted, it calls the renderer's `OSFontPrintErrorMsg("")`. Its purpose
  (keeping the display and the disc error message serviced during a long read) is inferred, not traced.
  The texture loader swaps in its own callback around its reads (`src/LyN/K3D/K3D_8026E6CC.cpp:433`).
- `fn_8003D0F0` (`time_8003CE48.cpp:184`) queues every read. Once the layer is initialised (`fn_8003D8B8`,
  `time_8003D8B0.cpp:63`: `DVDInit`, enable flag, `OSCreateAlarm`) it counts reads in flight and arms a
  one-second alarm when the count leaves 0; the alarm handler `fn_8003CED4` (`:101`) sets `lbl_8054DCE4`, and
  the completion wrapper `fn_8003CEE0` (`:106`) cancels or re-arms the alarm before calling the real callback.
  So `lbl_8054DCE4` means "a disc read has been pending for a second". Its reader was not looked up.

### 6.4 Asynchronous variants

- `fn_8003D6D8` (R4: `STD_b_IOReadFileAsyncWait`, `time_8003CE48.cpp:337`): same two paths, but instead of
  spinning the thread calls `OSWaitSemaphore` and the DVD callback (`fn_8003D6D0`) signals it. Used by loader
  threads through `fn_8003E900`.
- `fn_8003DA60` (`time_8003D8B0.cpp:118`): clones the file object (`fn_8003D3BC`: a second `DVDFastOpen` and
  a second 64 KiB buffer), seeks, and starts the read with `fn_8003D8F0` (`:73`) as callback, which copies
  out of the buffer, queues the next piece until the request is complete, then calls the user callback from
  the DVD callback (interrupt context on the console) and puts the clone on a list (`fn_8003DA24`).
  `fn_8003D8B0` -> `fn_8003D820` (`time_8003CE48.cpp:376`) frees the listed clones; the frame loop calls it
  (`src/LyN/ViD/ViD_8006A8B8.cpp:599`). `BIG::b_ReadFileHeaderAsync` (`IO_8002B8B0.cpp:287`) and
  `BIG::RefsReadFileHeaderAsync` use it; their callbacks byte-swap the result.
- `fn_8003DCA8` (`time_8003D8B0.cpp:184`) waits for a command block to finish (spin, no idle callback).

### 6.5 What the port has to provide

| Engine entry point | Wii behaviour | Host replacement |
|---|---|---|
| `fn_8003D1B4`, `fn_8003D3BC`, `fn_8003D370` | Open by disc path, clone, close | Open the archive on the host file system (or in the disc image), case-insensitive names |
| `fn_8003DD08`, `fn_8003DDA4` | Seek, length | Same |
| `fn_8003D550` | Blocking read, spins and pumps the idle callback | Read in the background and keep pumping the host's events and frame while waiting, or load on a worker thread and never block the main loop. No 32-byte alignment rules, no read-ahead window needed. |
| `fn_8003D6D8` | Blocking read on a loader thread (semaphore) | A plain blocking read on that thread |
| `fn_8003DA60`, `fn_8003D8B0` | Callback from interrupt context, deferred clean-up | Worker read; deliver the callback on the main thread at the point where `fn_8003D8B0` is called |
| `fn_8003DDE0`, `fn_8003CED4` | Idle callback, one-second alarm | Keep the idle callback hook; the alarm can go |
| `fn_80066734`, `fn_800668C0`, `fn_80066990` | NAND preloading cache | Return 0 |

Callers assume that a callback of `fn_8003DA60` may run before the call returns only when the data was already
in the buffer (`time_8003D8B0.cpp:149`), and that the destination of a read is at least `size` rounded up to
32 bytes long where the caller itself rounded the size (for example `fn_8003F760`, `time_8003EF90.cpp:411`).

## 7. What is inside the archives

All figures come from `tools/bigfile.py info`, `types` and `verify --deep`.

| | `RS2.bbf` | `RS2.wii.sns.BF` | `RS2.$hd$.bik.BF` |
|---|---|---|---|
| Size in bytes | 792,416,203 | 604,421,032 | 1,308,773,332 |
| Entries (capacity) | 9,197 (9,197) | 2,126 (11,000) | 116 (1,000) |
| File table blocks | 1 | 2 | 1 |
| Directories | 1 | 602 | 105 |
| Stored data, bytes | 537,985,375 | 602,047,628 | 1,308,464,260 |
| Unpacked data, bytes | 788,141,500 | 602,047,628 | 1,308,464,260 |
| Slack inside the reservations, bytes | 252,164,464 | 0 | 0 |
| Entry kinds | 3,985 plain, 948 LZO1X, 1,321 block streams, 701 plain "never pack", 2,242 shortcuts | 2,126 plain | 116 plain |
| What the entries are | see below | RIFF/WAVE, all 2,126 | Bink 1 video, signature `BIKi`, all 116 |

Sound entries (observed in data): RIFF `WAVE` with format tag 0x5050, chunks `fmt ` (18 bytes), `fact`
(16 bytes, contains the tag `LyN `), sometimes `cue `, then `data`; mono or stereo, mostly 32,000 Hz. The
configuration text names the encoder format `ngcadpcm`. The RIFF header fields are little-endian; the byte
order of the sample data is not checked yet.

`RS2.bbf` by extension of the stored name (observed in data; the roles in the last column are read off the
names and the first bytes, not off the loaders):

| Extension | Entries | Storage | Content |
|---|---|---|---|
| `.wol` | 4,453 | plain or LZO1X | World object list: a small data block (4 bytes in two thirds of them, at most 9,732) + reference table |
| `.sns` | 2,126 | shortcut | Sound, data in `RS2.wii.sns.BF` |
| (none) | 1,321 | block stream | Binary data streams, name = key in hex (table below) |
| `.bin` | 698 | plain, flag 2 | Binary data streams stored unpacked: 696 of pass 3, 1 of pass 4, 1 with a 913xxxxx key |
| `.wog` | 432 | plain | World group: reference table only |
| `.bik` | 116 | shortcut | Video, data in `RS2.$hd$.bik.BF` |
| `.efg`, `.efc`, `.efl` | 10, 5, 1 | LZO1X | Compiled script data, first word 0xC0DEC0EF or 0xC0DEC0DE |
| `.fcg`, `.fct`, `.fcl`, `.h`, `.var` | 10, 5, 1, 1, 1 | LZO1X | Script source text |
| `.cfg` | 7 | LZO1X or plain | Configuration text (`default.cfg` is the one the header points to) |
| `.crv` | 6 | LZO1X | Curves |
| `.mdl`, `.grp`, `.mic`, `.smx` | 1 each | LZO1X or plain | Script model, library group, microphone and mix settings |

Binary data streams of `RS2.bbf` by key prefix (pass and level as decoded by `fn_8002BE1C`):

| Key prefix | Pass | Entries | Stored bytes | Unpacked bytes | Loader |
|---|---|---|---|---|---|
| FFFxxxxx | 1 | 696 | 163,847,427 | 330,488,224 | World data (`WOR_80074424.cpp:257`) |
| FEFxxxxx | 2 | 450 | 210,822,482 | 286,291,684 | Textures (`:302`) |
| FDFxxxxx | 3 | 696 | 157,747,260 | 157,747,260 | Sound library (`:324`); stored plain |
| FCFxxxxx | 4 | 19 | 1,207 | 1,384 | Text (`:385`) |
| FBFxxxxx | 5 | 49 | 2,464,215 | 10,454,999 | Not traced; the payloads carry a `MAGMA` tag (UI middleware data) |
| 913xxxxx | 6 (key unchanged) | 108 | 634,127 | 1,748,640 | Files named by a reference table (`:417`) |

Where byte order needs a closer look for the port (section 2): pass 2 (texture pixels in GX formats),
pass 1 (geometry, display lists and animation data; the configuration text builds the `trl` animation type for
Wii with an option named `-bigendian`), pass 3 (ADPCM sound headers and samples) and pass 5 (Magma data, read
by the Magma library and not by the `Priv_Read` helpers). The values the loaders read one at a time are
little-endian in all passes.

## 8. The tool

```
python tools/bigfile.py info ARCHIVE                 header fields, counts, totals
python tools/bigfile.py list ARCHIVE [--long]        offset, reserved, stored, unpacked, refs, flags, key, path
python tools/bigfile.py types ARCHIVE                entries per extension / leading bytes / stream key prefix
python tools/bigfile.py verify ARCHIVE [--deep]      structure; --deep unpacks everything and checks the CRCs
python tools/bigfile.py extract ARCHIVE OUTDIR [--filter GLOB] [--raw] [--follow]
```

Get the archives out of the disc image first (extracted game data must stay under `build/tmp/`):

```
tools_bin/dtk.exe vfs cp "orig/RD2E41/Red Steel 2 (USA).rvz:files/RS2.bbf" build/tmp/bf/
python tools/bigfile.py verify build/tmp/bf/RS2.bbf --deep
python tools/bigfile.py extract build/tmp/bf/RS2.bbf build/tmp/bf/out --filter "*.cfg"
```

`verify` checks: the magic; that the table blocks hold the number of records the header announces; unique
keys; that the header, the table blocks and all entry reservations lie inside the file, do not overlap and add
up to the file size; that header + data + references fit in each reservation; that the block tables add up;
that shortcuts hold a `<$shadow$>/` path. `--deep` unpacks every packed entry, compares the sizes and checks
the CRC-32 of every entry that has one. All three archives pass both forms. A deep check of `RS2.bbf` takes
about three minutes (the LZO1X decoder is plain Python).

`extract` writes the unpacked data under the stored path, the reference table to `<path>.refs` and a shortcut
to `<path>.lnk`; `--follow` writes the target of a shortcut instead, taken from the shadow archive beside the
main one, which gives the sounds and videos their real names. A repeated name gets its key as a prefix.

## 9. Not known yet

- Header `+0x08`, `+0x34` to `+0x40`, `+0x48` to `+0x50`; file record `+0x70`, `+0x78`, `+0x7C`, `+0x84`;
  entry header `+0x10` to `+0x1F`; directory record `+0x50`; reference record words 1 and 2.
- Flag bit 1 of the entry header: no code that tests it was found.
- Who opens the pass 5 and pass 7 streams, and the layout of every stream payload (each loader's own format).
- Whether anything reads the in-memory copies of file record `+0x58` and `+0x70`: the name table that holds
  them is freed in `BIG::b_Open`, so probably nothing does on the retail path.
- How the video player and the sound streamer reach their shortcut targets in detail (through
  `b_OpenDynAccess` by key, as described in 5.5 and 5.6, or through another caller); only the archive side was
  traced.
- The save files (NAND, `src/LyN/SAV/`) are a separate format and are not covered here.
