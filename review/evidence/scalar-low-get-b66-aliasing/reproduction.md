# Reproduction — Fix p521_scalar_get_b66 in the exhaustive-test scalar when output overlaps input

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_low_impl.h`
- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/scalar_low_impl.h:112-119` (`p521_scalar_get_b66`) — FND-357206
- `p521/src/scalar_low.h:10-13` (`typedef uint32_t p521_scalar`) — FND-357206
- `p521/src/scalar.h:13-25` (`EXHAUSTIVE_TEST_ORDER include of scalar_low.h and scalar typedef`) — FND-357206
- `p521/src/tests_exhaustive_order_impl.h:48-52` (`ex_scalar_bytes calls p521_scalar_get_b66 with a local scalar and out buffer`) — FND-357206

## Suggested fix for FND-357206

Read `*a` into a local before the memset, or serialize into a local 66-byte
buffer and copy it to `bin`, or add `restrict` and document the non-overlap
requirement.
