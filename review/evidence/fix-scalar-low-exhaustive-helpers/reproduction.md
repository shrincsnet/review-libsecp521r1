# Reproduction — Fix small-order scalar helpers (cadd_bit, inverse aliasing) and cover their codec edge cases

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_low_impl.h`
- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/scalar_low_impl.h:65-72` (`p521_scalar_cadd_bit`) — FND-270771
- `p521/src/scalar_impl.h:269-286` (`p521_scalar_cadd_bit`) — FND-270771
- `p521/src/scalar.h:36` (`p521_scalar_cadd_bit declaration`) — FND-270771
- `p521/src/scalar_low.h:12-13` (`p521_scalar`) — FND-270771
- `p521/src/curves/p521_exhaustive_groups.h:8-64` (`EXHAUSTIVE_TEST_ORDER group definitions (7, 17, 61)`) — FND-270771
- `src/assumptions.h:25-27` (`UINT_MAX <= UINT32_MAX assumption`) — FND-270771
- `p521/src/scalar_low_impl.h:168-190` (`the small-order inverse, its forwarding variable-time entry point, and the closing assertion`) — FND-141606
- `p521/src/scalar_impl.h:12-20` (`the compile-time switch that selects the small-order file, and the aliasing-safe full-size inverse f`) — FND-141606
- `p521/src/tests.c:260-440` (`the eight unit-test calls, including the one pair taken from a single array`) — FND-141606
- `p521/src/tests_exhaustive_order_impl.h:88-105` (`the exhaustive scalar check that would catch the fault if any call aliased`) — FND-141606
- `p521/src/scalar_low_impl.h:74-119` (`p521_scalar_set_b66, p521_scalar_set_b66_wide, p521_scalar_set_b66_seckey, p521_scalar_get_b66`) — FND-125160
- `p521/src/tests_exhaustive_order_impl.h:74-116` (`ex_test_scalar`) — FND-125160

## Suggested fix for FND-270771

In `p521/src/scalar_low_impl.h` (lines 65-72), assert `VERIFY_CHECK(bit < 521)` and compute `2^bit mod EXHAUSTIVE_TEST_ORDER` in `uint32_t` arithmetic instead of `1U << bit` with a `bit < 32` guard.

## Suggested fix for FND-141606

One in-place call in the test that already checks the product is one.

## Suggested fix for FND-125160

Reclassify the confirmed gap as an informational coverage finding and add explicit assertions in the exhaustive scalar test for the base, wide, and secret-key parsers on the group order, `2^521 - 1`, `2^521`, and all-`0xff` encodings.
