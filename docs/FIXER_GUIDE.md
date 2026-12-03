# Fixer agent guide (second pass over near-miss functions)

You improve functions that the first pass left `// NONMATCHING`. You are given a batch: a few source
files and, for each, the non-matching functions with their current score.

Rules:
1. Read `docs/DISCOVERIES.md` completely first. The recipes most likely to fix near-misses:
   - **stack-slot order of vector/object locals** -> inline wrapper functions for engine out-pointer calls
     (top of DISCOVERIES), or pass call results straight into the argument list.
   - **one `bne`/`beq` off after `fcmpo` + `cror`** -> the goto-polarity table in DISCOVERIES (the
     condition was inverted; this is a real logic bug, fix it).
   - **StaticInit base register computed late** -> `#pragma push / opt_propagation off / pop` around it.
   - **Action_GetNextState / MSGLIB_* / per-class templates** -> copy the matching reference version.
   - **universe table with offset > 0x7FFF** -> array index on a `long*` base.
   - **struct copy loop (lwzu/stwu)** -> real struct layout + compiler-generated copy.
   - **register allocation only** -> declaration order, uninitialised declaration then assignment,
     compound assignment (`x *= k`), re-reading a member instead of caching it.
2. Before editing a file, run `python tools/fmatch.py check <file> -q > build/tmp/fix_<name>_before.txt`
   and count the `[OK]` lines. After your edits, the `[OK]` count of the whole file must NOT go down
   (helpers moving or pragmas can break neighbours). If it does, revert that change.
3. At most ~5 attempts per function. Keep a change only if that function's score goes up and nothing
   else in the file gets worse. Update or remove its `// NONMATCHING: x%` comment.
4. Only edit the files in your batch. Scratch files go to `build/tmp/fix_<batch>/`. Never create
   stub bodies, never delete a function. Do not spawn subagents.
5. Report: per function, before% -> after%, and any new generic trick (one line each).
