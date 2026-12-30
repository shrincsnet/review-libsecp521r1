# Recorded evidence — Make CI build the p521 configurations it claims to cover

Question: Should CI exercise the INT64 precompute branch, order-61 exhaustive tests with the struct kernel, and the ECMULTWINDOW and ECMULTGENKB matrix settings for p521?

## FND-119017 — CI never compiles or tests the SECP256K1_WIDEMUL_INT64 branch of precompute_ecmult.c

- Severity: **informational** · Reviews: 2
- Full record: [FND-119017](https://shrincs.review/findings/FND-119017/)

In libsecp521r1 (5576d1da), precompute_ecmult.c L21-29 branches on SECP256K1_WIDEMUL_INT64 (32-bit 21x25) vs #else (64-bit 9x58). Across all CI workflows and scripts, precompute_ecmult runs only on 64-bit INT128 (check_repro.sh L41, gcp_worker.py L310/311/318); the INT64 branch is never compiled.

### What is happening

Across every GitHub Actions workflow and CI script in `libsecp521r1`, the 32-bit `#if defined(SECP256K1_WIDEMUL_INT64)` branch of `precompute_ecmult.c` (and `precompute_ecmult_gen.c`) is never compiled or executed. Only the 64-bit `#else` branch runs in CI (`p521/ci/check_repro.sh` line 41 and `p521/ci/gcp_worker.py` lines 310, 311 and 318), because every CI invocation of `precompute` or non-default `ECMULT_WINDOW_SIZE` uses default 64-bit `CFLAGS=-O2` without `-DUSE_FORCE_WIDEMUL_INT64`.

### Why it matters

Only as a build and test-coverage gap. Default `ECMULT_WINDOW_SIZE=13` builds compile the tracked `src/precomputed_ecmult.c` directly, and the `INT64` branch is syntactically sound today. However, 32-bit hosts building with custom `ECMULT_WINDOW_SIZE != 13` compile and run `precompute_ecmult` on the fly (`p521/Makefile` lines 64–66); any regression in the `INT64` branch would pass CI undetected.

## FND-181701 — EXHAUSTIVE_TEST_ORDER=61 is never compiled with USE_FORCE_WIDEMUL_INT128_STRUCT in CI

- Severity: **informational** · Reviews: 3
- Full record: [FND-181701](https://shrincs.review/findings/FND-181701/)

At commit 5576d1da, no CI job pairs EXHAUSTIVE_TEST_ORDER=61 with USE_FORCE_WIDEMUL_INT128_STRUCT. Struct builds cover order 17 in ci.sh and order 7 in ci_win.bat; order 61 runs only native INT128 and INT64, so WINDOW_G=5 never runs with the 9x58 struct kernel.

### What is happening

This is about the libsecp521r1 reference implementation, not SHRINCS itself. No CI job compiles `EXHAUSTIVE_TEST_ORDER=61` with `USE_FORCE_WIDEMUL_INT128_STRUCT`. Order 7 is covered by `ci_win.bat` and order 17 by the Linux `ci.sh` row, but order 61 runs only with native INT128 and INT64. Order 61 selects `WINDOW_G=5` (precomputed_ecmult.h L26-28), the largest exhaustive window, so its small-order scalar and table code never runs against the 9x58 struct kernel or the 32-bit-halves scalar helpers.

### Why it matters

Coverage gap only, not a runtime defect. The struct kernel and 32-bit helpers do run under orders 7 and 17, and all three orders run under native INT128 and INT64. A defect specific to the order-61 `WINDOW_G=5` table build with `INT128_STRUCT` would pass every current pinned job.

## FND-185579 — CI matrix ECMULTWINDOW and ECMULTGENKB settings do not reach the p521 build

- Severity: **informational** · Reviews: 3
- Full record: [FND-185579](https://shrincs.review/findings/FND-185579/)

At 5576d1da ci.yml sets ECMULTWINDOW and ECMULTGENKB in 8 matrix entries (15 job cells), but p521/ci/ci.sh reads neither: it hardcodes -DECMULT_WINDOW_SIZE=13 and the p521 headers default COMB_BLOCKS=11, COMB_TEETH=6, so no pinned job builds another p521 window or comb table.

### What is happening

This concerns libsecp521r1, not SHRINCS itself. Every p521 job builds window 13 and comb `(11, 6)` even where the matrix sets `ECMULTWINDOW` 2 or 4 or `ECMULTGENKB` 2 or 86. The window-2 and window-4 non-exhaustive tables, the comb `(2, 5)` and `(43, 6)` tables supported by `p521/src/precompute_ecmult_gen.c`, and the `p521/Makefile` non-13 regeneration path are never compiled or run by a pinned job; only exhaustive builds select other windows.

### Why it matters

Coverage gap only, not a runtime defect. The default tables and three wide-multiply backends are tested in C. A macro mismatch with the tracked generated tables, a broken non-13 regeneration path, or a recoding error for another comb value would pass every current job.
