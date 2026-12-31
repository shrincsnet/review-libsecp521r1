# Reproduction — Read inp_g_sc before invoking the callback in ecmult_multi_simple_var

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult.h`
- `p521/src/ecmult_impl.h`
- `p521/src/tests_exhaustive.c`

## Cited source locations

- `p521/src/ecmult.h:24-27` (`p521_ecmult_multi_var`) — FND-369449
- `p521/src/ecmult_impl.h:491-522` (`p521_ecmult_multi_simple_var`) — FND-369449
- `p521/src/ecmult_impl.h:661-693` (`p521_ecmult_multi_var`) — FND-369449
- `p521/src/tests_exhaustive.c:124-149` (`tests_exhaustive.c multi_var equivalence test`) — FND-369449

## Suggested fix for FND-369449

Copy `*inp_g_sc` into a local scalar before line 501, or document in `p521/src/ecmult.h` that `inp_g_sc` must not overlap memory mutated by `cb`.
