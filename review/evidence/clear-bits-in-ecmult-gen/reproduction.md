# Reproduction — Wipe the scalar-derived `bits` local in p521_ecmult_gen

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_gen_impl.h`

## Cited source locations

- `p521/src/ecmult_gen_impl.h:47-112` (`p521_ecmult_gen: bits at L73-82 not among wipes L108-111`) — FND-171052
- `p521/src/ecmult_gen_impl.h:72-82` (`tooth loop writes bits from rotated scalar words`) — FND-171052
- `p521/README.md:74-75` (`README explicit stack scrubbing claim`) — FND-171052

## Suggested fix for FND-171052

Clear `bits` with a compiler-resistant wipe at the end of each block or register an explicit `secp256k1_memclear_explicit` after the loop, and verify the generated code does not keep an uncleared copy.
