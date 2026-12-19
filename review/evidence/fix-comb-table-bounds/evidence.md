# Recorded evidence — Fix out-of-bounds comb table writes and guard COMB_TEETH range

Question: Should the comb table generation callers pass a pointer that does not write across inner-array bounds, and should a compile-time guard reject COMB_TEETH > 8?

## FND-116527 — Comb table writes cross inner-array bounds and COMB_TEETH>8 overflows tooth_pts[8]

- Severity: **informational** · Reviews: 3
- Full record: [FND-116527](https://shrincs.review/findings/FND-116527/)

Confirms MIS-002477 on GRV-078346: both callers pass &arr[0][0] into p521_ecmult_gen_compute_table, writing 320 (default) and 2 (exhaustive) elements past the inner array (ISO C 6.5.6p8 UB), and -DCOMB_TEETH>=9 without -DVERIFY overflows stack array tooth_pts[8].

### What is happening

That no-out-of-bounds conclusion fails in two distinct ways in the pinned source. First, both call sites pass `&table[0][0]` from a two-dimensional array (`[11][32]` and `[2][2]`) into `p521_ecmult_gen_compute_table`, which indexes `table[0..total-1]` flatly, crossing the inner sub-array boundary (`320` elements past `table[0]` in the default build and `2` past row 0 in the exhaustive build, violating ISO C array-bound rules). Second, `precomputed_ecmult_gen.h` allows `-DCOMB_TEETH` overrides with no compile-time range guard, and `VERIFY_CHECK` compiles away when `VERIFY` is undefined, letting `COMB_TEETH >= 9` write past the stack array `tooth_pts[8]`.

### Why it matters

A reader or maintainer relying on this archived record would assume the comb-table generator is strictly bounds-safe under ISO C sanitizers and macro overrides, missing both the flat-indexing subobject violation in default builds and the unguarded stack overflow on `tooth_pts[8]` in non-`VERIFY` override builds.
