> **Historical.** This is the report written on 2026-12-03, when only the game scripts had been worked on.
> Current numbers are in [PROGRESS.md](PROGRESS.md) and the plan is in [ROADMAP.md](ROADMAP.md).

# Red Steel 2 (RD2E41) decompilation - status report (2026-12-03)

Last commit: `7800165`. All work agents are stopped; the tree builds with 0 compile errors.

## Headline numbers (RSO module `Ai2CppWiiFinal`, the SCR2CPP game-script code)

| Metric | Value |
|---|---|
| Functions matching byte-for-byte | **14 683 / 16 173 (90.79 %)** |
| Code bytes in matching functions | **1 677 576 / 2 668 588 (62.86 %)** |
| Source files | 733 (`src/Ai2CppWiiFinal/PNNNN_*.cpp`), 0 compile errors |

Byte coverage is lower than function coverage because most of the remaining
functions are the big ones (state machines, `InitiliazeSettings`, damage handlers).

### What remains (1 490 functions)

| Bucket | Count | Meaning |
|---|---|---|
| 99 - 100 % | 420 | register/stack-slot permutations only |
| 95 - 99 % | 347 | small layout or allocation differences |
| 90 - 95 % | 149 | |
| 80 - 90 % | 137 | |
| < 80 % | 231 | partial reconstructions (often large) |
| no source yet | ~206 | mostly compiler-generated `@N@12@` virtual-base thunks (appear once class layouts are right) plus ~12 large functions (see `build/tmp/lead/r3_miss4.txt`) |

Every non-matching function is marked `// NONMATCHING: x%` with a short reason.

## What was done

1. **Infrastructure** (see `docs/AGENT_GUIDE.md`): patched dtk, dual linker (GC/1.3.2 for the DOL,
   Wii/1.1 for the RSO), empirically found RSO flags, `tools/fmatch.py` (per-function compile + diff),
   `tools/classgen.py` (class hierarchies with virtual bases from the binary), `tools/asm2c.py`,
   `tools/progress.py`, scanners `find_mangle_mismatch.py`, `find_missing_ctx.py`,
   `find_branch_inversions.py`, `strlabels.py`, `fixer_batches.py`.
2. **First pass**: all 427 RSO packets decompiled by Haiku agents (~84 % functions).
3. **Fixer round 1** (83 Haiku batches) and **round 2** (93 Haiku batches on near-misses): ~89.5 %.
4. **Round 3** (started): Sonnet agents on >= 90 % near-misses and Opus agents on large missing functions.
   About 15 of 76 Sonnet batches and 4 of 5 Opus jobs completed before stopping: +~200 functions,
   +5.6 % bytes. Sonnet typically matched 70-100 % of each batch; Opus wrote 30+ large missing functions.
5. **Knowledge base**: `docs/DISCOVERIES.md` (compiler behaviour / matching recipes) and
   `docs/FIXER_GUIDE.md` (fixer rules + per-batch tricks) hold everything learned; read them before
   continuing.

## Correctness notes

Many "near misses" were real logic bugs in the first-pass source, fixed to follow the binary
(inverted float guards, wrong constants such as `0x10001` vs `0x10000001`, wrong case values,
`.y` vs `.z`, missing statements, wrong call targets / vtable slots / object arguments). The ones that
change behaviour and deserve a human look are listed in `docs/FOLLOWUPS.txt` ("Logic review" lines).

## Not done yet

- **Round 3 remainder**: Sonnet batches 0, 2, 7, 11, 13-27 were stopped mid-run (their files were
  checked: anything that regressed or failed to compile was reverted to the last commit), and batches
  28-75 of `build/fixer_batches3.json` were never started. The Opus job on
  `build/tmp/lead/r3_miss4.txt` (P0250/P0299/P0310/P0367-P0370 large functions) was stopped part-way.
  Regenerate batches with `python tools/fixer_batches.py --min 90 --fns-per-batch 10 --out build/fixer_batches3.json`
  after `python tools/progress.py`.
- **Open problems** (DISCOVERIES "Open" sections): first debug-string `addi rX,rY,0` vs `mr`;
  big SCR2CPP model-table switches (P0133); a possible inliner-threshold difference for small vector
  helpers (`docs/FOLLOWUPS.txt`).
- **Linking**: see `docs/RELINK.md` (branch `relink`): the RSO now has TU splits and links fully from
  source with `--non-matching`; 154 units are byte-identical including data and are linked from source
  in the matching build. Per-file worklist: `docs/RELINK_WORKLIST.md`.
- **main.dol** (engine, SDK) has not been started.

## How to resume

```
python tools/progress.py                      # tally + writes build/matched_rso.json
python tools/fixer_batches.py --min 90 --fns-per-batch 10 --out build/fixer_batches3.json
# launch Sonnet agents with build/tmp/lead/r3_prompt.txt (replace NN/NNN with the batch index)
```
