# Recorded evidence — Write generated headers atomically in the p521 Python tools

Question: Should the p521 generator scripts build their output in memory and replace the committed headers atomically, so a failed run cannot leave a truncated file?

## FND-207480 — Remaining p521 Python generators truncate committed headers in place without atomic replace

- Severity: **low** · Reviews: 3
- Full record: [FND-207480](https://shrincs.review/findings/FND-207480/)

All four remaining p521/tools Python generators open committed headers directly with open(..., 'w') without temp-file staging or os.replace; gen_moduledata.py truncates roasbeef_vectors.h at L59 before parsing any input vector file at L63, and p521/Makefile lacks .DELETE_ON_ERROR.

### What is happening

This finding concerns the build-tooling generators in `libsecp521r1`, not the SHRINCS protocol. Every remaining Python generator opens its committed header directly with `open(..., "w")` without temp-file staging or `os.replace`. Notably, `p521/tools/gen_moduledata.py` (L59-69) truncates `p521/src/testdata/roasbeef_vectors.h` before calling `parse_kv()` on any of the six vector files (L63), so an input read or parse error destroys the committed header. `gen_testdata.py` (L181-182), `gen_wycheproof.py` (L59, L152), and `gen_exhaustive_groups.py` (L199-200) also truncate in place, and `p521/Makefile` lacks `.DELETE_ON_ERROR`. Unlike the C precompute generators, all five Python scripts raise an exception and exit non-zero on error rather than exiting 0.

### Why it matters

An interrupted run, disk-full condition, or malformed input leaves a committed header empty, partial, or split across two files until restored with git. There is no direct runtime cryptographic impact once headers are regenerated cleanly.
