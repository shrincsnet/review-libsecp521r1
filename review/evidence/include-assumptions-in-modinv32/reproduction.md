# Reproduction — Include the portability assumptions header from modinv32_impl.h

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modinv32_impl.h`

## Cited source locations

- `p521/src/field_21x25_impl.h:9-14` (`unconditional #include of modinv32_impl.h at L13 with no assumptions.h in the block`) — FND-389104
- `p521/src/modinv32_impl.h:28-40` (`p521_modinv32_mul_30: signed int64 carry c, r->v[i] = (int32_t)c & M30, then c >>= 30 (L35)`) — FND-389104
- `src/assumptions.h:66-75` (`unconditional STATIC_ASSERTs that >> on negative int8/int16/int32/int64 sign-extends`) — FND-389104
- `p521/src/p521_impl.h:14-18` (`#include "assumptions.h" at L16: the route that carries the asserts into the library units`) — FND-389104
- `p521/src/scalar_impl.h:14-22` (`modinv32_impl.h selected only when SECP256K1_WIDEMUL_INT128 is undefined (the int64 lane)`) — FND-389104
- `p521/src/field.h:27-33` (`field_21x25.h selected when SECP256K1_WIDEMUL_INT64 is defined`) — FND-389104

## Suggested fix for FND-389104

Include the portability header from the 21x25 field header beside the inversion file, or better from the inversion file itself, so no later unit reaches the shift code unchecked. One line, no change to emitted code.
