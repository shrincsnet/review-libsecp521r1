# Reproduction — Fail the build when generator table parameters do not match the checked-in table

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/precompute_ecmult_gen.c`
- `p521/src/precomputed_ecmult_gen.h`

## Cited source locations

- `p521/src/precomputed_ecmult_gen.h:29-41` (`COMB_BLOCKS`) — FND-109911
- `p521/src/precompute_ecmult_gen.c:38-70` — FND-109911
- `p521/src/ecmult_gen_impl.h:47-112` (`p521_ecmult_gen`) — FND-109911

## Suggested fix for FND-109911

Let precompute_ecmult_gen.c write a preprocessor test of the parameters, with an #error branch,
into the generated file, as the parent library's table file has. Or drop the #ifndef.
