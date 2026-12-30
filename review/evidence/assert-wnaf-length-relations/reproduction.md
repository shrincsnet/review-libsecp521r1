# Reproduction — Assert wNAF length relations in the curve generator

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/tools/gen_curve.py`

## Cited source locations

- `src/secp521r1/p521/src/curves/secp521r1.h:59-69` (`P521_SC_BITS, P521_SC_SPLIT_G, P521_WNAF_LEN, P521_WNAF_HALF_LEN literals and split comment`) — FND-195730
- `src/secp521r1/p521/src/ecmult_impl.h:131-152` (`P521_DEFINE_ECMULT_WNAF length guard and high-scalar condition`) — FND-195730
- `src/secp521r1/p521/src/ecmult_impl.h:183-201` (`wNAF buffers, half-buffer pointers and STATIC_ASSERT(2 * HALF_LEN >= LEN)`) — FND-195730
- `src/secp521r1/p521/src/ecmult_impl.h:235-251` (`full-width and split-half generator wNAF calls`) — FND-195730
- `src/secp521r1/p521/src/scalar_impl.h:589-612` (`p521_scalar_split_g hardcodes the 261-bit split`) — FND-195730
- `p521/tools/gen_curve.py:197-207` (`standalone copy of the same four literal constants`) — FND-195730

## Suggested fix for FND-195730

Add two assertions to `check_bounds()` before the headers are written: one requiring `P521_WNAF_LEN == P521_SC_BITS + 1`, and one requiring `P521_WNAF_HALF_LEN >= P521_SC_SPLIT_G + 1`.
