# Reproduction — Add edge-case tests for scalar helpers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`
- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:89-102` (`p521_sc_csub_n`) — FND-120914
- `p521/src/scalar_impl.h:269-286` (`p521_scalar_cadd_bit`) — FND-120914
- `p521/src/tests.c:315-355` (`test_scalar p521_scalar_cadd_bit tests`) — FND-120914
- `p521/src/ctime_tests.c:100-110` (`run_primitive_ctime_tests scalar_cadd_bit call`) — FND-120914
- `p521/src/scalar_impl.h:486-495` (`p521_scalar_is_zero`) — FND-121773
- `p521/src/tests.c:283-312` (`run_scalar_tests p521_scalar_is_zero checks`) — FND-121773
- `p521/src/scalar_impl.h:13-16` (`EXHAUSTIVE_TEST_ORDER dispatch excluding 9x64 scalar_impl.h`) — FND-257562
- `p521/src/scalar_impl.h:252-267` (`p521_scalar_add (9x64 production implementation returning overflow at L266)`) — FND-257562
- `p521/src/tests.c:243-450` (`run_scalar_tests (all 9 p521_scalar_add calls at L259, 321, 334, 362, 382, 403, 416, 417, 428 discar`) — FND-257562
- `p521/src/testdata/secp521r1.h:32-49` (`p521_sc_vecs[16] (8 non-overflowing and 8 overflowing scalar addition vectors)`) — FND-257562
- `p521/src/ctime_tests.c:98-98` (`run_field_scalar_group_ctime_tests (p521_scalar_add return value discarded)`) — FND-257562
- `p521/src/tests_exhaustive_order_impl.h:105-114` (`ex_test_scalar (L109-110 sole return-value check in repo, compiled against scalar_low_impl.h only)`) — FND-257562
- `p521/src/scalar_low_impl.h:55-63` (`small-order p521_scalar_add stub (separate implementation tested by ex_test_scalar)`) — FND-257562
- `p521/src/ecmult_gen_impl.h:114-173` (`p521_ecmult_gen_blind (132-byte SHAKE256 squeeze split at offset 66 for TASK-960171)`) — FND-257562
- `p521/src/scalar.h:13-15` (`EXHAUSTIVE_TEST_ORDER scalar backend include switch`) — FND-182461
- `p521/src/scalar.h:41-49` (`p521_scalar_cond_negate declaration at L46`) — FND-182461
- `p521/src/scalar_impl.h:537-544` (`p521_scalar_cond_negate 9x64 definition`) — FND-182461
- `p521/src/scalar_low_impl.h:142-149` (`p521_scalar_cond_negate low-order definition`) — FND-182461
- `p521/src/ctime_tests.c:92-108` (`run_field_scalar_group_ctime_tests cond_negate call`) — FND-182461
- `p521/src/tests_exhaustive.c:8-10` (`EXHAUSTIVE_TEST_ORDER suite include switch`) — FND-182461
- `p521/src/scalar.h:38` (`p521_scalar_shr_int`) — FND-267940
- `p521/src/scalar_impl.h:334-346` (`p521_scalar_shr_int`) — FND-267940
- `p521/src/scalar_low_impl.h:158-166` (`p521_scalar_shr_int`) — FND-267940
- `p521/src/tests.c:338-353` (`run_scalar_tests (p521_scalar_shr_int check)`) — FND-267940
- `p521/src/ctime_tests.c:106-109` (`run_field_scalar_group_ctime_tests (p521_scalar_shr_int call)`) — FND-267940
- `p521/src/scalar_low_impl.h:210-214` (`p521_scalar_split_g`) — FND-267940
- `p521/src/tests_exhaustive_order_impl.h:74-116` (`ex_test_scalar`) — FND-267940
- `p521/src/scalar.h:43-43` (`p521_scalar_is_one declaration`) — FND-304631
- `p521/src/scalar_impl.h:496-503` (`p521_scalar_is_one nine-word loop`) — FND-304631
- `p521/src/tests.c:287-291` (`product of x and inverse called one`) — FND-304631
- `p521/src/tests.c:308-313` (`n+1 reduced by set_b66 and set_b66_wide called one`) — FND-304631
- `p521/src/tests.c:374-379` (`random scalar inverse product called one`) — FND-304631
- `p521/src/tests_exhaustive_order_impl.h:81-102` (`ex_test_scalar is_one on a and a*inv`) — FND-304631
- `p521/src/scalar_low_impl.h:132-135` (`small-order p521_scalar_is_one single comparison`) — FND-304631

## Suggested fix for FND-120914

Add tests in `p521/src/tests.c` calling `p521_scalar_cadd_bit(&x, 0, 1)` from `x = n - 1` (expecting `0`), `p521_scalar_cadd_bit(&x, 520, 1)` from `x = 2^520`, and a `flag == 0` check at `n - 1`.

## Suggested fix for FND-121773

Add a loop in `p521/src/tests.c` setting each single power of two `2^b` (for `b = 0..520`, or at minimum bits `0, 31, 32, 63` in every limb `d[0..7]` plus `512` and `520` in `d[8]`) via `p521_scalar_cadd_bit` from `0` and asserting `p521_scalar_is_zero(&s) == 0`, alongside `p521_scalar_is_zero(&zero) == 1`.

## Suggested fix for FND-257562

Capture and assert the `p521_scalar_add` return value in `p521/src/tests.c` across both `a + b < n` and `a + b >= n` cases, including exact `1 + (n - 1) = n`.

## Suggested fix for FND-182461

Add assertions in `tests.c` for the 9x64 definition and in `tests_exhaustive_order_impl.h`
for the low-order definition: for `r` in {0, 1, n - 1, mid-range}, check that flag 1
yields `n - r` (0 -> 0) with return -1 and flag 0 yields the same `r` with return +1.

## Suggested fix for FND-267940

Add tests in p521/src/tests.c covering full-width scalars with nonzero bits in every word d[0] through d[8] (including group order minus 1 and 2^520) at shift counts n = 1, 8, and 15, and test every small-order scalar value in ex_test_scalar in p521/src/tests_exhaustive_order_impl.h, or remove the unused helper.

## Suggested fix for FND-304631

Add a check that `p521_scalar_is_one` is false for a scalar with d[1..8] nonzero (for example 1 + 2^128, built with `p521_scalar_cadd_bit` on d[2]) and true for canonical 1; the existing single-bit loop cases already check 1.
