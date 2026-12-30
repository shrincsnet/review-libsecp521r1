# Reproduction — Document and check the limb < 2^62 input limit of field squaring

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/curves/secp521r1_field_mul.h`
- `p521/src/field_9x58_impl.h`
- `p521/tools/gen_curve.py`

## Cited source locations

- `p521/src/curves/secp521r1_field_mul.h:85-87` (`emitted invariant comment (accumulator margin only)`) — FND-137256
- `p521/src/field_9x58_impl.h:21-34` (`p521_fe_impl_verify`) — FND-137256

## Suggested fix for FND-137256

Put the limbs-below-2^62 condition in the header's invariant comment and at the shift sites; assert it for square inputs in the C bounds check, or add a stress case above 2^62 that must be rejected.
