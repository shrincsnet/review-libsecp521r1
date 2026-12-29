# Reproduction — Make p521_scalar_get_b66 safe when the output buffer overlaps the scalar

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar.h`
- `p521/src/scalar_impl.h`
- `p521/src/tests.c`

## Cited source locations

- `p521/src/scalar.h:17-20` (`p521_scalar struct`) — FND-159872
- `p521/src/scalar_impl.h:242-250` (`p521_scalar_get_b66`) — FND-159872

## Suggested fix for FND-159872

Serialize into a local 66-byte buffer and copy it to `bin` after all limb reads, or add `restrict` and document the non-overlap requirement.
