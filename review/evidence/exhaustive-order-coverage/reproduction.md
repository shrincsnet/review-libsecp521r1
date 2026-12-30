# Reproduction — Cover HD zero-child rejection and the Schnorr verify fallback in exhaustive-order tests

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:179-197` (`the reduction, the addition and the rejection that only a zero child triggers`) — FND-142923
- `p521/src/scalar_low_impl.h:74-94` (`the small-order wide reduction, taken modulo the order`) — FND-142923
- `p521/src/tests_exhaustive_order_impl.h:17-29` (`eight modules enabled, and the includes that follow, none of which tests them`) — FND-142923
- `p521/src/test_verify.c:163-208` (`the fixed-vector test and its three derivation calls, each asserting success`) — FND-142923
- `p521/src/p521_impl.h:857-892` (`p521_schnorr_verify_equation (defensive infinity guard L860-862, Antipa fast path L864-876, fallback`) — FND-262717
- `p521/src/modules/schnorrsig/main_impl.h:98-125` (`secp521r1_schnorrsig_verify (public wrapper calling p521_schnorr_verify_equation at L124)`) — FND-262717
- `p521/src/modules/schnorrsig/main_impl.h:211-249` (`secp521r1_adaptor_preverify (public wrapper calling p521_schnorr_verify_equation at L248)`) — FND-262717
- `p521/src/test_verify.c:238-274` (`test_roasbeef_vectors (full-order Schnorr/adaptor verification calls using nonzero SHAKE256 challeng`) — FND-262717
- `p521/src/tests_exhaustive.c:16-294` (`Full-order tests_exhaustive.c (includes p521_impl.h with ENABLE_MODULE_SCHNORRSIG at L20-25, never c`) — FND-262717
- `p521/src/tests_exhaustive_order_impl.h:191-240` (`ex_test_ecdsa_schnorr (asserts only == 1 on valid signatures under EXHAUSTIVE_TEST_ORDER)`) — FND-262717
- `p521/src/tests_exhaustive_order_impl.h:325-366` (`ex_test_modules (MuSig and adaptor verification calls at L331-332, 335, 355, 358, 360 assert only ==`) — FND-262717
- `p521/src/tests.c:371-450` (`run_scalar_tests (never invokes p521_schnorr_verify_equation)`) — FND-262717

## Suggested fix for FND-142923

A single derivation call in the small-order driver.

## Suggested fix for FND-262717

Add direct unit tests in `p521/src/tests_exhaustive.c` calling `p521_schnorr_verify_equation` with `e == 0` (valid, mismatched, and `s == 0` infinity cases) and infinity inputs, plus negative checks in `p521/src/tests_exhaustive_order_impl.h`.
