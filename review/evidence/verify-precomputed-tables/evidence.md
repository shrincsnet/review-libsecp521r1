# Recorded evidence — Add independent verification of all shipped precomputed P-521 tables

Question: Should the test suite or CI independently verify every entry of the shipped precomputed tables (p521_pre_g, p521_pre_g_261, and the 352-entry comb table p521_ecmult_gen_prec_table) against an independent reference?

## FND-243821 — Shipped P-521 verification tables lack constant-time check and leave over 71% of p521_pre_g_261 unread

- Severity: **informational** · Reviews: 3
- Full record: [FND-243821](https://shrincs.review/findings/FND-243821/)

In libsecp521r1, no selftest, unit test, reference script, or reproducibility step compares shipped precomputed tables against constant-time p521_fe_inv or an independent reference. Across make check and check-ctime, at least 1,466 of 2,048 p521_pre_g_261 entries (71.58%) are never read.

### What is happening

This finding concerns the external `libsecp521r1` library, not SHRINCS. No selftest, unit test, exhaustive test, Python reference script, or reproducibility check compares shipped table entries against constant-time `p521_fe_inv` or an independent oracle. `p521_selftest_passes` (`p521_impl.h`, lines 89–118) checks zero entries, `tests.c` never links the tables, and `check_repro.sh` only reruns the variable-time generators. Because ECDSA disables the split-generator path (`ecmult_impl.h`, lines 217–232), at least 1,466 of 2,048 entries (71.58%) in `p521_pre_g_261` are never read across `make check` and `make check-ctime`.

### Why it matters

Independent Python verification confirmed all 4,096 verification entries and 352 comb entries match exact P-521 arithmetic, so no active corruption exists. However, a variable-time inversion or table regression in any unread entry would pass every self-check, test suite, and reproducibility diff while disagreeing with other implementations.

## FND-115705 — Precomputed 352-entry comb table lacks independent all-entry test coverage

- Severity: **informational** · Reviews: 2
- Full record: [FND-115705](https://shrincs.review/findings/FND-115705/)

In libsecp521r1, no test independently checks all 352 precomputed comb table entries against reference.py. EXHAUSTIVE_TEST_ORDER recomputes only a 2x2 table with the same C generator, and full-order tests hit only selected scalars. Shipped table entries check out.

### What is happening

In reality, the exhaustive small-order test mode replaces the production table of 352 entries with a tiny four-entry table and recomputes it using the exact same C generator function. Meanwhile, the full-order test suite only exercises the production table indirectly on a small set of chosen scalars rather than looping over every entry. The Python reference script has no comb-table logic at all, and the reproducibility script only compares the C generator against itself, leaving a gap where an untested entry bug could go unnoticed.

### Why it matters

An independent check confirmed that all 352 shipped table entries are currently mathematically correct and on the curve, so there is no active runtime bug. However, without independent all-entry verification, future generator or table changes could silently introduce a subtle corruption.
