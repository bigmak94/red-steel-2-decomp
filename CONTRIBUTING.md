# Contributing

Thanks for looking. This project has two halves and needs different skills for each:

- **Decompilation**: turning PowerPC functions back into C++ that compiles to the same machine code.
- **The port**: a PC platform layer, a native build, and VR on top. None of this has started, so there is a lot of
  room to shape it.

Current numbers are in [docs/PROGRESS.md](docs/PROGRESS.md), the plan is in [docs/ROADMAP.md](docs/ROADMAP.md), and
the project site has a browsable work list.

## Ground rules

1. **No game files.** No binaries, disc images, assets, or dumps of original assembly or data. Short assembly
   excerpts to explain a diff are fine. You need your own copy of the game.
2. **Do not use leaked material.** Public decompilations and public symbol maps are fine as references. Leaked
   source code or SDKs are not, and a contribution based on them will be declined.
3. **Nothing that matched may stop matching.** A pull request must not lower the score of any function it does
   not improve. Run the checker on every file you touched.
4. **Logic comes first.** The code will be compiled for other platforms, so a function that follows the original
   exactly at 97% is worth more than one that reaches 100% through a trick that is wrong elsewhere.

## How the work is divided

| Area | Path | Unit of work | Guide |
|---|---|---|---|
| Game scripts (`Ai2CppWiiFinal.rso`) | `src/Ai2CppWiiFinal/` | packet `P0000`-`P0427`, one file per class | [AGENT_GUIDE](docs/AGENT_GUIDE.md), [FIXER_GUIDE](docs/FIXER_GUIDE.md) |
| LyN engine (main.dol) | `src/LyN/<subsystem>/` | packet `D0001`-`D0549` | [MAIN_DOL_GUIDE](docs/MAIN_DOL_GUIDE.md), [engine map](docs/MAIN_DOL_ENGINE_MAP.md) |
| Magma UI, Wii layer, edgeAnim (main.dol) | `src/Magma/` | packet `D0550`-`D0794` | [MAGMA_SETUP](docs/MAGMA_SETUP.md) |
| Nintendo SDK, MSL, runtime, libjpeg | `src/sdk/` | one library folder | [SDK import notes](docs/MAIN_DOL_SDK_IMPORT.md) |
| Linking from source | `config/`, `configure.py`, `tools/relink/` | one translation unit | [RELINK](docs/RELINK.md) |
| Port and VR | not created yet | one issue | [VR_PORT_PLAN](docs/VR_PORT_PLAN.md) |

A packet is a group of neighbouring functions, usually one or two source files, sized for one sitting.
[docs/DISCOVERIES.md](docs/DISCOVERIES.md) collects what has been learned about how this compiler behaves. It is
long; search it for the pattern you are stuck on before spending an evening on it.

## Claiming work

Each area has a tracking issue. Before you start:

1. Pick a packet from the work list on the site or from [docs/PROGRESS.md](docs/PROGRESS.md).
2. Comment on the area's tracking issue with the packet id, for example "taking D0131".
3. If you stop, say so, so that someone else can pick it up. A claim with no activity for two weeks is treated as free.

Port tasks are ordinary issues: comment on the issue to take it. For anything larger than one packet or one
issue, open an issue describing the approach first.

## Workflow for a decompilation change

```sh
python tools/packets_dol.py --show D0131            # what is in the packet (packet_prompt.py for P packets)
python tools/fmatch.py asm <symbol>                 # the original assembly
# edit the file
python tools/fmatch.py check <file> <symbol>        # score and diff of one function
python tools/fmatch.py check <file> -q              # every function in the file, before you commit
```

Conventions the existing code follows:

- Functions stay in address order within a file.
- A function that is not exact keeps your best attempt with a comment on the line above it:
  `// NONMATCHING: 93.2% register allocation of the pair temporaries differs`. Give the score and the real reason.
- **Never write stub bodies.** CodeWarrior inlines small functions defined earlier in a file, which breaks callers
  that already matched. Declare what you have not written.
- The file must compile. A compile error counts as zero for the whole file.
- A trick that only exists to match and would be wrong on a 64-bit target or another compiler gets a `PORT NOTE`
  comment giving the natural form, and a line in [docs/FOLLOWUPS.txt](docs/FOLLOWUPS.txt).
- If matching showed that existing source had the logic wrong (an inverted comparison, a wrong constant), say so
  in the pull request. Those fixes matter more than the score.
- Compiler flags (`tools/fmatch_flags.json`) and the files in `config/` are shared by everyone. Change them in a
  pull request of their own, with evidence.

## Pull requests

- Keep one pull request to one packet or one topic.
- In the description, paste the `fmatch.py check <file> -q` output for each file you touched, or a before and
  after count ("12 of 17 exact, was 9").
- Do not regenerate `docs/PROGRESS.md` or the site data in your pull request. A maintainer refreshes them, which
  avoids merge conflicts.
- There is no CI yet, because checking a build needs the game. A maintainer runs the checker on your files before
  merging.

## Using AI assistants

Most of the first pass was written by AI coding agents driven by the checker, and the guides in `docs/` are written
so that an agent can follow them. You are welcome to work the same way. The rules do not change: you are
responsible for what you submit, the checker output goes in the pull request, and nothing may regress.

## Naming things

Most engine functions are still `fn_XXXXXXXX`. A rename needs evidence: a debug string, a script API name, or the
same function in Raving Rabbids: Travel in Time, which uses the same engine and has a public symbol map (see
[docs/LYN_SYMBOLS_FROM_R4.md](docs/LYN_SYMBOLS_FROM_R4.md)). Put the evidence in the pull request. Renames touch
`config/RD2E41/symbols.txt`, so send them separately from code changes.

## Questions

Use GitHub Discussions for questions and ideas, and issues for concrete work items and bugs.
