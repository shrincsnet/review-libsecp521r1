# Recorded evidence — Return uint32_t from scalar bit-extraction helpers

Question: Should p521_scalar_get_bits_limb32 and p521_scalar_get_bits_var return uint32_t instead of unsigned int so 32-bit comb words are not truncated on 16-bit int targets?

## FND-116612 — p521_scalar_get_bits_limb32 returns unsigned int, truncating 32-bit comb words on 16-bit int targets

- Severity: **low** · Reviews: 2
- Full record: [FND-116612](https://shrincs.review/findings/FND-116612/)

In libsecp521r1, p521_scalar_get_bits_limb32 and p521_scalar_get_bits_var return unsigned int instead of upstream uint32_t, while src/assumptions.h permits 16-bit int. On 16-bit int builds, p521_ecmult_gen truncates every 32-bit comb word to 16 bits, and scalar_low_impl.h fails to compile.

### What is happening

This finding concerns `libsecp521r1`, not SHRINCS itself. Unlike upstream `src/scalar.h`, lines 26 and 29, which return `uint32_t`, `p521/src/scalar.h`, lines 28 and 29, and `p521/src/scalar_impl.h`, lines 155, 169, and 172, return `unsigned int` and cast the extracted window to `unsigned int`. Meanwhile, `p521/src/scalar_low_impl.h`, lines 38 and 47, still define both functions returning `uint32_t`. On a sixteen-bit `int` platform, every thirty-two-bit word returned to `p521_ecmult_gen` loses its upper sixteen bits without warning, and exhaustive-order builds fail to compile due to conflicting return types.

### Why it matters

On standard thirty-two-bit-`int` platforms, `unsigned int` holds thirty-two bits and behaviour is unaffected. On sixteen-bit `int` embedded targets permitted by `src/assumptions.h`, virtually every runtime generator multiplication—public-key derivation, signing, and blinding—silently computes the wrong curve point even with untouched precomputed tables.
