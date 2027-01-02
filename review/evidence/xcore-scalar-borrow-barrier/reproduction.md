# Reproduction — Add value barriers to scalar subtract-borrow and cond_negate against xcore branch lowering

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:58-70` — FND-394451
- `p521/src/scalar_impl.h:72-81` — FND-394451
- `p521/src/scalar_impl.h:512-523` — FND-394451
- `p521/src/scalar_impl.h:537-544` — FND-394451
- `p521/src/ecmult_gen_impl.h:43-64` — FND-394451
- `p521/src/ecmult_const_impl.h:91-97` — FND-394451
- `p521/src/modules/hd/main_impl.h:88-96` — FND-394451
- `p521/src/modules/hd/main_impl.h:173-187` — FND-394451
- `p521/src/p521_impl.h:501-548` — FND-394451
- `p521/src/p521_impl.h:593-605` — FND-394451
- `p521/src/p521_impl.h:634-638` — FND-394451
- `p521/src/p521_impl.h:674-678` — FND-394451
- `p521/src/p521_impl.h:718-721` — FND-394451

## Suggested fix for FND-394451

Pass the intermediate and output borrow bits through a compiler value barrier before shifting or subtracting, following the volatile mask pattern already used elsewhere in the same file. Also read the negation flag through a volatile local before computing the returned sign.
