# Recorded evidence — Wipe the scalar-derived `bits` local in p521_ecmult_gen

Question: Should p521_ecmult_gen clear its block-scoped `bits` variable the same way it already clears `recoded`, `adds`, `add` and `neg`?

## FND-171052 — p521_ecmult_gen leaves a scalar-derived bits local on the stack when it returns

- Severity: **low** · Reviews: 3
- Full record: [FND-171052](https://shrincs.review/findings/FND-171052/)

In libsecp521r1 p521_ecmult_gen never clears its block-scoped uint32_t bits local though it wipes recoded, adds, add and neg. A stack probe of pinned source recovered the exact bits value for four keys at O0/O2 with clang 21 and gcc16; its low six bits are scalar bits 480/488/496/504/512/520.

### What is happening

In `libsecp521r1`, `bits` keeps garbage above bit six and, in its low six bits, six scalar bits from positions 480, 488, 496, 504, 512 and 520 of the recoded scalar `d = gn + scalar_offset`. The variable is never cleared. A stack probe built from the source recovered the exact expected 32-bit value after `p521_ecmult_gen` returned for four keys at both `-O0` and `-O2` with two compilers, so the residue is real rather than only source-level.

### Why it matters

Low severity: reading the dead stack requires a separate memory disclosure. On a fresh context `scalar_offset` is a fixed public constant, so the residue directly exposes six bits of the secret nonce or scalar; after `context_randomize` the offset is secret, but the residue remains a function of secret scalar material and six bits of the blinded scalar.
