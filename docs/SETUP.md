# Setup

This gets you from a fresh clone to a build that reproduces the original game files byte for byte, and to the
per-function checker that all decompilation work uses.

You need your own copy of **Red Steel 2, USA version (`RD2E41`)**. Nothing from the game is in this repository.

## 1. Tools

| Tool | Why | Notes |
|---|---|---|
| Python 3.11+ | build generator and all project scripts | on `PATH` |
| ninja | runs the build | `pip install ninja` works |
| Rust (cargo) and a C compiler | build the patched decomp-toolkit | one time only, see step 3 |
| git | | |

The compilers (Metrowerks CodeWarrior for GameCube and Wii), binutils, objdiff and sjiswrap are downloaded by
`configure.py` on the first run. On Linux and macOS the compilers run through [wibo](https://github.com/decompals/wibo),
which is also downloaded for you. Day-to-day work has only been done on Windows so far; see
[Linux and macOS](#linux-and-macos) for what is known about other systems.

## 2. Game files

Put your disc image (ISO, RVZ, WBFS and similar) in `orig/RD2E41/`. decomp-toolkit reads the files it needs from the
image on the first build. Extracted files work too: use Dolphin's "Extract Entire Partition" on the data partition
so that you get `orig/RD2E41/sys/main.dol` and `orig/RD2E41/files/`.

Everything under `orig/` is ignored by git. Do not commit game files, and do not paste large amounts of original
assembly or data into issues or pull requests.

## 3. Patched decomp-toolkit

The game keeps its script code in an RSO module that exports `_ctors` and `_dtors` itself. Stock decomp-toolkit stops
with "Multiple symbols with name _ctors", so the project uses decomp-toolkit v1.9.1 with two small patches:

- `tools/dtk_rso_ctors.patch`: do not add `_ctors`/`_dtors` when the module already has them.
- `tools/relink/dtk_allow_missing_exports.patch`: adds `--allow-missing-exports` to `dtk rso make`, needed only for
  the non-matching relink build.

```sh
mkdir tools_src tools_bin
git clone --branch v1.9.1 https://github.com/encounter/decomp-toolkit tools_src/decomp-toolkit
cd tools_src/decomp-toolkit
git apply ../../tools/dtk_rso_ctors.patch
git apply ../../tools/relink/dtk_allow_missing_exports.patch
cargo build --release
cp target/release/dtk ../../tools_bin/dtk        # dtk.exe on Windows
cd ../..
```

`tools_src/` and `tools_bin/` are ignored by git.

## 4. Build

```sh
python configure.py --dtk tools_bin/dtk.exe     # tools_bin/dtk on Linux and macOS
ninja
```

The first build splits the game into objects, writes assembly for every function to `build/RD2E41/`, links
everything back together and compares the result with `config/RD2E41/build.sha1`. A passing build ends with `OK`
for `main.dol`, `Ai2CppWiiFinal.rso` and `LynWiiRetail.sel`.

Two linkers are in use on purpose: `GC/1.3.2` for main.dol and `Wii/1.1` for the RSO. Please do not unify them.

## 5. The per-function checker

All decompilation work goes through `tools/fmatch.py`. It needs the build from step 4.

```sh
python tools/fmatch.py find Katana                        # search function names
python tools/fmatch.py asm fn_8003B650                    # original assembly of one function
python tools/fmatch.py check src/LyN/MTH/MTH_8003A620.cpp -q   # compile a file and score every function in it
python tools/fmatch.py check src/LyN/MTH/MTH_8003A620.cpp fn_8003B650   # one function, with a side-by-side diff
python tools/fmatch.py data lbl_8054F370                  # contents of a data label (string, table, constant)
```

`check` prints `[OK]` for a function identical to the original and a percentage otherwise. Compilers and flags come
from `tools/fmatch_flags.json`, chosen by the folder a file is in. Do not pass your own.

Looking at a unit of work:

```sh
python tools/packet_prompt.py P0042          # a game-script packet
python tools/packets_dol.py --show D0131     # an engine or Magma packet
```

Run `packets_dol.py` and `dol_map.py` only with `--show`. Without it they regenerate the packet table and would
renumber packets that other people refer to.

## 6. Measuring progress

```sh
python tools/progress_all.py        # about 20 minutes: checks every file, then writes the reports
python tools/progress_all.py report # only rewrite docs/PROGRESS.md and the site data from the last scan
```

## Optional: objdiff

The build also writes `objdiff.json`, so [objdiff](https://github.com/encounter/objdiff) can be pointed at the
project folder for a graphical diff of the script units. Engine files are not in the ninja build yet (see
[ROADMAP.md](ROADMAP.md), stage 3), so use `fmatch.py` for those.

## Optional: m2c first drafts

`tools/m2c_draft.py SYMBOL` produces a rough C draft with [m2c](https://github.com/matt-kempster/m2c). Clone m2c
anywhere and set `M2C_DIR` to its folder.

## Linux and macOS

Nobody has reported a full build on Linux or macOS yet ([issue #19](https://github.com/bigmak94/red-steel-2-decomp/issues/19)).
What has been prepared:

- The project scripts no longer name Windows programs themselves. `tools/hosttools.py` picks `objdiff-cli` and
  `dtk` without the `.exe` suffix and starts the Metrowerks compilers through `build/tools/wibo`, which
  `configure.py` downloads. To use something else, set `RS2_WRAPPER`, for example `RS2_WRAPPER=wine`.
- Header folders are spelled in git the way the `#include` lines spell them, so the sources also resolve on a
  case-sensitive file system. `python tools/check_includes.py` reports any include that only resolves when case is
  ignored; run it after importing headers on Windows.
- Use `tools_bin/dtk` in the commands above instead of `tools_bin/dtk.exe`.

If you try it, please report on the issue whether `ninja` ends with three `OK` lines and whether
`python tools/fmatch.py check src/LyN/MTH/MTH_8003A620.cpp -q` prints scores.

## Troubleshooting

- **`cargo build` of decomp-toolkit fails in a `-sys` crate or at link time**: several of its dependencies are C
  code (zstd, bzip2, lzma, mimalloc), so cargo needs a C compiler next to Rust. On Windows without the Visual
  Studio C++ tools and Windows SDK, install the `x86_64-pc-windows-gnu` Rust toolchain and a MinGW-w64 GCC, point
  `CC` and `AR` at that GCC, and if rustc reports `error calling dlltool` add
  `RUSTFLAGS="-C dlltool=<path to dlltool.exe>"`.

- **"Multiple symbols with name _ctors"**: the stock dtk is being used. Pass `--dtk tools_bin/dtk.exe` to `configure.py`.
- **A file that matched now shows a low score after you added a function**: CodeWarrior inlines small functions
  defined earlier in the same file. Never leave stub bodies; declare functions you have not written.
- **`fmatch.py` cannot find a symbol**: delete `build/fmatch_index.json`; it is rebuilt on the next run.
