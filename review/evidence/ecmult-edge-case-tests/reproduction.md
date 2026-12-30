# Reproduction — Cover ecmult infinity, Antipa fallback, and split-generator edge cases in tests

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult.h`
- `p521/src/tests_exhaustive.c`
- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/ecmult_const_impl.h:60-124` (`p521_ecmult_const (untested infinity guard at L72-75; offset/add/half at L86-97 for TASK-959954)`) — FND-265142
- `p521/src/tests_exhaustive_order_impl.h:162-167` (`ex_test_ecmult (loop starts at p = 1, skipping group[0] infinity despite comment)`) — FND-265142
- `p521/src/tests_exhaustive.c:181-315` (`full-order ecmult_const tests (5 calls at L194, 203, 215, 263, 312; all finite base points)`) — FND-265142
- `p521/src/ctime_tests.c:131-139` (`run_field_scalar_group_ctime_tests (sole ctime ecmult_const call passes p521_ge_const_g)`) — FND-265142
- `p521/src/ecmult_impl.h:43-80` (`p521_ecmult_odd_multiples_table (VERIFY_CHECK(!a->infinity) at L47)`) — FND-265142
- `p521/src/eckey_impl.h:130-139` (`p521_eckey_pubkey_tweak_mul (production caller; finite key guaranteed by secp521r1_pubkey_load)`) — FND-265142
- `p521/src/modules/silentpayments/main_impl.h:68-88` (`p521_sp_create_shared_secret (production caller; asserts !p521_ge_is_infinity at L73)`) — FND-265142
- `p521/src/scalar_impl.h:252-267` (`p521_scalar_add (verified for TASK-959954 q = 2^521 - k_off crossing)`) — FND-265142
- `p521/src/scalar_impl.h:568-587` (`p521_scalar_half (verified for TASK-959954 s_pre = NC -> s = 2^520)`) — FND-265142
- `p521/src/ecmult_impl.h:385-460` (`p521_ecmult_verify_antipa Co-Z build and fallback paths`) — FND-122260
- `p521/src/tests_exhaustive.c:210-294` (`tests_exhaustive p521_ecmult_verify_antipa calls`) — FND-122260
- `p521/src/tests_exhaustive_order_impl.h:180-189` (`ex_test_ecmult p521_ecmult_verify_antipa call`) — FND-122260
- `p521/src/ecmult_impl.h:216-256` (`p521_ecmult (split-G wNAF setup and accumulation loop)`) — FND-241425
- `p521/src/tests_exhaustive.c:99-160` (`test_ecmult_multi_scratch (g_sc = n - 12345)`) — FND-241425
- `p521/src/tests_exhaustive.c:185-289` (`main (small-scalar 1..64, zero, and 16-iter 521-bit loops)`) — FND-241425
- `p521/src/scalar_impl.h:589-612` (`p521_scalar_split_g`) — FND-241425
- `p521/src/curves/secp521r1.h:62-69` (`P521_SC_N, P521_SC_SPLIT_G, P521_WNAF_HALF_LEN`) — FND-241425
- `p521/src/ecmult_impl.h:398-401` — FND-289153
- `p521/src/ecmult_impl.h:460-489` — FND-289153
- `p521/src/p521_impl.h:857-892` — FND-289153
- `p521/src/modules/schnorrsig/main_impl.h:224-248` — FND-289153
- `p521/src/tests_exhaustive.c:209-222` — FND-289153
- `p521/src/tests_exhaustive.c:279-292` — FND-289153
- `p521/src/tests_exhaustive_order_impl.h:191-208` — FND-289153
- `p521/src/tests_exhaustive_order_impl.h:325-336` — FND-289153
- `p521/src/tests_exhaustive_order_impl.h:341-365` — FND-289153
- `p521/src/test_verify.c:238-274` — FND-289153
- `p521/src/test_verify.c:448-458` — FND-289153
- `p521/src/ctime_tests.c:228-250` — FND-289153
- `p521/fuzz/fuzz_p521.c:123-133` — FND-289153
- `p521/src/ecmult_impl.h:109-119` — FND-297285
- `p521/src/ecmult_impl.h:176-257` — FND-297285
- `p521/src/ecmult_impl.h:396-496` — FND-297285
- `p521/src/precomputed_ecmult.h:17-43` — FND-297285
- `p521/src/precomputed_ecmult.c:1-8` — FND-297285
- `p521/src/precomputed_ecmult.c:2059` — FND-297285
- `p521/src/test_verify.c:70-116` — FND-297285
- `p521/src/test_verify.c:1079-1101` — FND-297285
- `p521/src/tests.c:1-662` — FND-297285
- `p521/src/tests_exhaustive.c:181-294` — FND-297285
- `p521/src/tests_exhaustive_order_impl.h:151-188` — FND-297285
- `p521/src/tests_exhaustive_order_impl.h:370-385` — FND-297285
- `p521/fuzz/fuzz_p521.c:49-150` — FND-297285
- `p521/fuzz/fuzz_p521.c:282-314` — FND-297285
- `p521/src/ecmult.h:17-22` — FND-184520
- `p521/src/ecmult_impl.h:131-169` — FND-184520
- `p521/src/ecmult_impl.h:380-384` — FND-184520
- `p521/src/ecmult_impl.h:460-466` — FND-184520
- `p521/src/ecmult_impl.h:468-488` — FND-184520
- `p521/src/p521_impl.h:856-873` — FND-184520
- `p521/src/group_impl.h:506-521` — FND-184520
- `p521/src/scalar_impl.h:589-612` — FND-184520
- `p521/src/scalar.h:51-58` — FND-184520
- `p521/src/curves/secp521r1.h:59-69` — FND-184520
- `p521/src/precomputed_ecmult.h:17-22` — FND-184520
- `p521/src/precomputed_ecmult.h:39-43` — FND-184520

## Suggested fix for FND-265142

Start the `tests_exhaustive_order_impl.h` line 163 loop at `p = 0` and add a full-order `tests_exhaustive.c` check calling `p521_ecmult_const` with `pts[0]` (infinity) and asserting `p521_gej_is_infinity`.

## Suggested fix for FND-122260

Add unit tests in `p521/src/tests_exhaustive.c` calling `p521_ecmult_verify_antipa` with `R == infinity` and `P == infinity` (with non-zero scalars), with `R == P` and non-zero scalars, and with a small-order or mock test that forces `coz_ok_R == 0` and `coz_ok_P == 0` against naive reference multiplication.

## Suggested fix for FND-241425

In `p521/src/tests_exhaustive.c`, add `p521_ecmult(&r_var, NULL, NULL, &k1)` checked against `ref1` in the 16-iteration 521-bit loop, plus explicit generator-only vectors `1 + 2^261` and `3 + 3 * 2^261` verified against `gej_mul_simple_ex` to force same-iteration collisions and nonzero `p521_pre_g_261` indices.

## Suggested fix for FND-289153

Add a direct verification-equation test with nonzero challenge e, finite P, R = -e*P, and s = 0, so w == 0 while v and u are nonzero; assert acceptance, plus a mismatched-R rejection. A case with s != 0 and e == 0 would pin the fallback.

## Suggested fix for FND-297285

Add a deterministic test that feeds a split 261-bit scalar producing digits +/-4091, +/-4093, or +/-4095, or compare all 2048 entries of both generator tables against an independent recomputation, so the last three entries of p521_pre_g_261 are exercised.

## Suggested fix for FND-184520

State the counting convention in p521/src/ecmult.h, line 17 and align it with p521/src/ecmult_impl.h, line 381 and p521/src/p521_impl.h, line 856, for example <= 262 loop calls, with at most 261 finite-point doublings.
