# Reproduction — Make gen_curve.py write generated headers atomically

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/tools/gen_curve.py`
- `p521/tools/test_gen_curve_atomic.py`

## Cited source locations

- `p521/tools/gen_curve.py:436-457` (`main(): check_bounds, direct open/write of secp521r1.h and secp521r1_field_mul.h`) — FND-114918
- `p521/tools/gen_curve.py:99-123` (`emit_secp521r1_h() assertions evaluated after the output file is truncated`) — FND-114918
- `p521/tools/gen_curve.py:40-96` (`check_bounds() runs before any output file is opened`) — FND-114918

## Suggested fix for FND-114918

Build both header strings before opening any output file, write each to a temporary file in the same directory, flush it, and atomically rename it into place only after both writes succeed. On failure, remove the temporary files and leave the prior headers intact.
