# Reproduction — Add tests for infinity, doubling and cancellation branches in group arithmetic

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`
- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/group_impl.h:190-241` (`p521_ge_impl_set_all_gej_var / p521_ge_set_all_gej_var`) — FND-263987
- `p521/src/modules/silentpayments/main_impl.h:460-491` (`p521_sp_check_label_batch`) — FND-263987
- `p521/src/ecmult_gen_compute_table_impl.h:45-77` (`p521_ecmult_gen_compute_table`) — FND-263987
- `p521/src/ecmult_impl.h:43-66` (`p521_ecmult_odd_multiples_table (EXHAUSTIVE_TEST_ORDER)`) — FND-263987
- `p521/src/tests.c:463-646` (`run_group_tests`) — FND-263987
- `p521/src/tests_exhaustive_order_impl.h:377-394` (`main (exhaustive subgroup & table setup)`) — FND-263987
- `p521/src/ecmult_impl.h:262-273` (`p521_coz_dblu_ge (p521_fe_normalize_weak at L266, p521_fe_add_int at L272)`) — FND-263987
- `p521/src/field_impl.h:96-142` (`p521_fe_normalize_weak / p521_fe_add_int`) — FND-263987
- `p521/src/group_impl.h:690-747` (`p521_gej_impl_add_zinv_var and p521_gej_add_zinv_var (untested infinity, doubling, and cancellation `) — FND-282144
- `p521/src/group.h:67-67` (`p521_gej_add_zinv_var declaration`) — FND-282144
- `p521/src/tests.c:574-644` (`run_group_tests (sole call to p521_gej_add_zinv_var at L613 on finite distinct points; omitted from `) — FND-282144
- `p521/src/tests_exhaustive_order_impl.h:118-149` (`ex_test_group (exhaustive pairwise addition loop covers add_var, add_ge_var, add_ge; omits p521_gej_`) — FND-282144
- `p521/src/tests_exhaustive.c:224-236` (`Full-order pairwise addition test (covers add_ge_var and add_ge; omits p521_gej_add_zinv_var)`) — FND-282144
- `p521/src/ecmult_gen_impl.h:149-152` (`p521_ecmult_gen_blind proj_blind set_bytes_mod and zero-to-one cmov (verified for TASK-958903)`) — FND-282144
- `p521/src/group_impl.h:379-399` — FND-296264
- `p521/src/group_impl.h:42-51` — FND-296264
- `p521/src/group_impl.h:402-405` — FND-296264
- `p521/src/group_impl.h:500-525` — FND-296264
- `p521/src/group.h:19-38` — FND-296264
- `p521/src/field.h:16-42` — FND-296264
- `p521/src/field.h:125-128` — FND-296264
- `p521/src/field_impl.h:70-84` — FND-296264
- `p521/src/tests.c:452-490` — FND-296264
- `p521/src/tests.c:574-637` — FND-296264
- `p521/src/tests_exhaustive.c:29-38` — FND-296264
- `p521/src/tests_exhaustive.c:181-236` — FND-296264
- `p521/src/tests_exhaustive_order_impl.h:118-127` — FND-296264
- `p521/src/tests_exhaustive_order_impl.h:386-403` — FND-296264
- `p521/src/testdata/secp521r1.h:55-78` — FND-296264

## Suggested fix for FND-263987

Add direct tests in run_group_tests in p521/src/tests.c covering length 0, all-infinity arrays, and mixed infinity-plus-finite batches against single-point conversion.

## Suggested fix for FND-282144

Call `p521_gej_add_zinv_var` for all `(i, j)` pairs inside `ex_test_group` in `p521/src/tests_exhaustive_order_impl.h`, and test `P + P`, `P + (-P)`, `O + P`, `P + O`, and `O + O` in `p521/src/tests.c`.

## Suggested fix for FND-296264

Add direct assertions for both canonical zero-Z infinity and the unit-Z affine-style infinity, with and without the optional ratio output, checking the flag, all three zero coordinates, the ratio equal to one, and verification success in both field backends.
