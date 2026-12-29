# Reproduction — Zero volatile sign-mask locals in p521_modinv64_normalize_62

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modinv64_impl.h`

## Cited source locations

- `p521/README.md:74-75` (`README.md`) — FND-125478
- `p521/src/modinv64_impl.h:88-134` (`modinv64_impl.h`) — FND-125478
- `p521/src/field_9x58_impl.h:406-415` (`field_9x58_impl.h`) — FND-125478
- `p521/src/group_impl.h:113-122` (`group_impl.h`) — FND-125478

## Suggested fix for FND-125478

Explicitly assign zero to both volatile sign-mask variables before returning from the normalization routine, forcing the compiler to emit zeroing stores to their stack slots alongside the existing temporary array scrub.
