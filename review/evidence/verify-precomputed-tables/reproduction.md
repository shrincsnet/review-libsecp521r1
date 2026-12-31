# Reproduction — Add independent verification of all shipped precomputed P-521 tables

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/tools/reference.py`

## Cited source locations

- `p521/src/precomputed_ecmult.c:8-4108` (`Shipped const p521_pre_g[2048] (L8-2057) and p521_pre_g_261[2048] (L2059-4108) verification tables`) — FND-243821
- `p521/src/precomputed_ecmult_gen.c:7-382` (`Shipped const p521_ecmult_gen_prec_table[11][32] comb table`) — FND-243821
- `p521/src/ecmult_compute_table_impl.h:16-49` (`p521_ecmult_compute_table and p521_ecmult_compute_two_tables using p521_ge_set_gej_var`) — FND-243821
- `p521/src/ecmult_gen_compute_table_impl.h:65-77` (`p521_ecmult_gen_compute_table converting comb entries via p521_ge_set_all_gej_var`) — FND-243821
- `p521/src/ecmult_impl.h:215-256` (`p521_ecmult split-G guard (use_split_g disabled when bits_na != 0) and p521_pre_g_261 read at L249`) — FND-243821
- `p521/src/ecmult_impl.h:460-489` (`p521_ecmult_verify_antipa split-G wNAF loop reading p521_pre_g_261 at L485`) — FND-243821
- `p521/src/p521_impl.h:89-118` (`p521_selftest_passes (touches zero precomputed table entries)`) — FND-243821
- `p521/src/tests.c:87-236` (`Field tests comparing p521_fe_inv vs p521_fe_inv_var without linking precomputed_ecmult*.c`) — FND-243821
- `p521/src/tests_exhaustive.c:184-294` (`Full-order small-multiple and 16-iteration random Antipa tests (208/2,048 p521_pre_g_261 coverage)`) — FND-243821
- `p521/src/tests_exhaustive_order_impl.h:378-379` (`Small-order runtime table regeneration using the same variable-time builders`) — FND-243821
- `p521/src/test_verify.c:235-460` (`Roasbeef Schnorr, Adaptor, and MuSig2 verification tests`) — FND-243821
- `p521/tools/reference.py:375-492` (`check_all() pure-Python self-check (never checks precomputed_ecmult.c or precomputed_ecmult_gen.c)`) — FND-243821
- `p521/tools/reference.py:1-50` (`reference.py`) — FND-115705
- `p521/src/precomputed_ecmult_gen.h:17-27` (`precomputed_ecmult_gen.h`) — FND-115705
- `p521/src/tests_exhaustive_order_impl.h:379` (`tests_exhaustive_order_impl.h`) — FND-115705
- `p521/src/tests_exhaustive.c:185-217` (`tests_exhaustive.c`) — FND-115705

## Suggested fix for FND-243821

Add a test or CI check verifying every entry of `p521_pre_g`, `p521_pre_g_261`, and `p521_ecmult_gen_prec_table` against constant-time `p521_fe_inv` or `reference.py`.

## Suggested fix for FND-115705

Add a test or CI check that independently computes all 352 signed-digit comb points in the Python reference script and verifies every entry in the committed C table.
