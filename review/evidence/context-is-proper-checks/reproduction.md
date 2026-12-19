# Reproduction — Check context_is_proper across context lifecycle and randomize APIs

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/p521_impl.h`

## Cited source locations

- `p521/src/p521_impl.h:67-77` (`p521_context_static_, secp521r1_context_static`) — FND-108216
- `p521/src/p521_impl.h:136-221` (`secp521r1_context_preallocated_clone_size, preallocated_clone, clone, preallocated_destroy, destroy`) — FND-108216
- `p521/src/p521_impl.h:751-758` (`secp521r1_context_randomize`) — FND-108216
- `p521/src/ecmult_gen.h:16-24` (`p521_ecmult_gen_context`) — FND-108216
- `p521/src/ecmult_gen_impl.h:17-31` (`p521_ecmult_gen_context_build, is_built, clear`) — FND-108216
- `p521/include/secp521r1.h:134-156` (`secp521r1_context_static, context lifecycle declarations`) — FND-108216
- `p521/include/secp521r1_preallocated.h:10-30` (`secp521r1_context_preallocated_* declarations`) — FND-108216
- `p521/UPSTREAM.md:1-39` (`Upstream sync ledger (src/secp256k1.c)`) — FND-108216

## Suggested fix for FND-108216

Add `p521_context_is_proper(ctx)` checking `p521_ecmult_gen_context_is_built(&ctx->ecmult_gen_ctx)` and enforce it across all six lifecycle and randomization APIs (allowing `NULL` in destroy), matching upstream `src/secp256k1.c`.
