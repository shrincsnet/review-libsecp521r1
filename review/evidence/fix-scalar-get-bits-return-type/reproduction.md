# Reproduction — Return uint32_t from scalar bit-extraction helpers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar.h`
- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/scalar.h:28-29` (`p521_scalar_get_bits_limb32, p521_scalar_get_bits_var`) — FND-116612
- `p521/src/scalar_impl.h:155-174` (`p521_scalar_get_bits_limb32, p521_scalar_get_bits_var`) — FND-116612
- `p521/src/scalar_low_impl.h:38-49` (`p521_scalar_get_bits_limb32, p521_scalar_get_bits_var`) — FND-116612
- `p521/src/ecmult_gen_impl.h:53-65` (`p521_ecmult_gen`) — FND-116612
- `src/assumptions.h:23-27` (`UINT_MAX <= UINT32_MAX`) — FND-116612

## Suggested fix for FND-116612

Change the return types and final cast of `p521_scalar_get_bits_limb32` and `p521_scalar_get_bits_var` in `p521/src/scalar.h` and `p521/src/scalar_impl.h` back to `uint32_t`, matching upstream `src/scalar.h` and `p521/src/scalar_low_impl.h`.
