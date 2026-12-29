# Recorded evidence — Reject comb table parameters that do not match the shipped precomputed table

Question: Should the P-521 comb headers fail to compile when COMB_BLOCKS or COMB_TEETH are out of range or differ from the dimensions of the shipped 11x32 table?

## FND-126195 — COMB_BLOCKS=0 override builds with warnings only and reaches a zero-iteration comb loop

- Severity: **low** · Reviews: 3
- Full record: [FND-126195](https://shrincs.review/findings/FND-126195/)

libsecp521r1's comb header has no range check on COMB_BLOCKS/COMB_TEETH. A COMB_BLOCKS=0 override compiles with warnings only on clang 14 and gcc 12 and then divides by zero in a zero-iteration comb loop; spacing stays >= 1 for all values >= 1.

### What is happening

No compile-time check enforces the lower bounds. Values of at least 1 give spacing of at least 1, so default and exhaustive-test builds are sound. But `COMB_BLOCKS=0` is accepted by clang 14 and gcc 12 with the project's warning flags: library and table TUs compile with warnings only, giving a zero-iteration block loop, a zero-length digit array and a runtime division by zero. `COMB_TEETH=0` or `-1` is likewise accepted by clang. The first generator multiplication faults.

### Why it matters

Only a build passing `COMB_BLOCKS=0` or `COMB_TEETH<=0` is affected; no shipped configuration does. The outcome is a loud fault, not a silent wrong key, so this is informational. A same-day null result claimed such overrides cannot compile; the checked-out sources show otherwise. Positive overrides are covered by earlier records.

## FND-174567 — Overriding COMB_BLOCKS or COMB_TEETH compiles against the fixed 11x32 comb table

- Severity: **low** · Reviews: 3
- Full record: [FND-174567](https://shrincs.review/findings/FND-174567/)

At libsecp521r1 5576d1da, precomputed_ecmult_gen.h accepts -DCOMB_BLOCKS or -DCOMB_TEETH, but precomputed_ecmult_gen.c still initializes 11x32 entries. -DCOMB_BLOCKS=12 zero-fills the 12th row and reads it with abs 0; no #error, static assert or VERIFY_CHECK rejects a mismatch with the macros.

### What is happening

Overrides change the array extent, spacing and index mask, but nothing checks the shipped initializer. With `-DCOMB_BLOCKS=12`, 11 of 12 rows are initialized and C zero-fills the last; block 11 recodes to `abs = 0` and adds the zero storage point x=0, y=0 (not on P-521). With `-DCOMB_TEETH=5`, a 16-entry row receives 32 initializers: the compiler warns and keeps the first 16, computed for spacing 8, not runtime spacing 10. `-DCOMB_TEETH=7` or 8 partly zero-fills rows, so high indices read zeros. No `#error`, static assertion or `VERIFY_CHECK` ties the table to the macros; the generator's teeth check and `tooth_pts[8]` are in `p521_ecmult_gen_compute_table`, not called by a normal build.

### Why it matters

Only non-default builds overriding these macros are affected; the default 11x6 build is unchanged. Such builds can compile and silently compute wrong generator multiplications from zero or wrongly spaced entries, misleading a developer retuning the comb. It is informational because no default deployment reaches it.
