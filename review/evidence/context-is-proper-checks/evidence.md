# Recorded evidence — Check context_is_proper across context lifecycle and randomize APIs

Question: Should the six context lifecycle and randomize APIs verify that the context is built, rather than only comparing against the static context pointer?

## FND-108216 — p521_impl.h omits context_is_proper across six context lifecycle and randomize APIs

- Severity: **low** · Reviews: 2
- Full record: [FND-108216](https://shrincs.review/findings/FND-108216/)

In rbitcoin-org/libsecp521r1, p521_impl.h checks pointer identity ctx != secp521r1_context_static instead of ecmult_gen_context_is_built across six lifecycle/randomize APIs, so randomize silently returns 1 on unbuilt contexts, clone propagates built==0, and destroy calls free() on non-heap buffers.

### What is happening

This concerns `rbitcoin-org/libsecp521r1`, not SHRINCS itself. Unlike upstream `src/secp256k1.c`, `p521/src/p521_impl.h` omits `context_is_proper` (checking `p521_ecmult_gen_context_is_built`) across those six functions. On an unbuilt context—reused after `secp521r1_context_preallocated_destroy` or byte-copied from `secp521r1_context_static`—`secp521r1_context_randomize` skips `p521_ecmult_gen_blind` (lines 754-756) and silently returns `1`. The clone APIs propagate `built = 0`, and `secp521r1_context_destroy` passes non-heap unbuilt buffers to `free`.

### Why it matters

Signing and key-generation entry points still check `p521_ecmult_gen_context_is_built`, so no unblinded signing occurs, and freeing a live preallocated context is uncaught upstream too. However, omitting `context_is_proper` weakens defense-in-depth: post-destroy reuse silently succeeds during randomization and cloning, and freeing unbuilt non-heap buffers causes undefined behavior instead of triggering `illegal_callback`.
