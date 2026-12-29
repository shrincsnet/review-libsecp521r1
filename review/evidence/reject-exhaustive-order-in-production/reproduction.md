# Reproduction — Fail the build when EXHAUSTIVE_TEST_ORDER is set outside the test runner

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/precompute_ecmult.c`

## Cited source locations

- `p521/src/curves/p521_exhaustive_groups.h:1-66` (`P521_EXHAUSTIVE_B_LIMBS`) — FND-126640
- `p521/src/group_impl.h:16-31` (`p521_ge_const_g`) — FND-126640
- `p521/src/p521_impl.h:89-118` (`p521_selftest_passes`) — FND-126640
- `p521/src/precompute_ecmult.c:50-89` (`main`) — FND-126640
- `p521/src/precomputed_ecmult.h:17-44` (`WINDOW_G`) — FND-126640
- `p521/src/precomputed_ecmult_gen.h:17-42` (`p521_ecmult_gen_prec_table`) — FND-126640

## Suggested fix for FND-126640

Require an explicit test-runner macro before allowing the exhaustive-test header and group substitution. Add a compile-time error to the table generator when the test macro is set, emit a window-size check inside the generated production branch, and check the generator against fixed NIST P-521 constants in the self-test.
