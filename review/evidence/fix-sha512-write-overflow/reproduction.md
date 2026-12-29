# Reproduction — Fix size_t wrap and length overflow in SHA-512 write

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/sha512.h`
- `p521/src/sha512_impl.h`

## Cited source locations

- `p521/src/sha512_impl.h:93-112` (`sha512_impl.h`) — FND-131871
- `p521/src/sha512.h:14` (`sha512.h`) — FND-131871
- `p521/src/p521_impl.h:800-812` (`p521_impl.h`) — FND-131871

## Suggested fix for FND-131871

Replace the addition check with a subtraction-based comparison against remaining buffer space, and track cumulative message length in a full one-hundred-twenty-eight-bit counter or reject inputs that would overflow.
