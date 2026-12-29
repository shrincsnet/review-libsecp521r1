# Recorded evidence — Guard ecmult_gen comb table allocation against size_t overflow

Question: Should the comb table generator check total*sizeof(p521_gej) for overflow before allocating on 16-bit size_t targets?

## FND-158931 — Default COMB_BLOCKS/COMB_TEETH wraps vs allocation on 16-bit size_t targets

- Severity: **low** · Reviews: 2
- Full record: [FND-158931](https://shrincs.review/findings/FND-158931/)

On 16-bit size_t targets permitted by src/assumptions.h (verified in clang msp430-elf and avr-unknown-elf LLVM IR), default COMB_BLOCKS=11, COMB_TEETH=6 (352 entries) wraps total*sizeof(p521_gej) to 23,872 B (release) or 28,096 B (VERIFY), overflowing by 65,536 B.

### What is happening

This finding concerns libsecp521r1, not SHRINCS. Unlike `p521/src/precompute_ecmult.c`, `p521/src/precompute_ecmult_gen.c` compiles with zero errors or warnings on real 16-bit `size_t` targets (`msp430-elf`, `avr-unknown-elf`) because its 47,872-byte stack table fits 16 bits. Inside `p521_ecmult_gen_compute_table`, however, `total * sizeof(p521_gej)` wraps modulo `2^16`. Emitted LLVM IR calls `@malloc(i16 23872)` instead of 89,408 bytes in release, and `@malloc(i16 28096)` instead of 93,632 bytes under `-DVERIFY`.

### Why it matters

If the wrapped allocation succeeds, line 67 writes all 352 Jacobian entries, overflowing past entry 93 (release) or 105 (`VERIFY`) across 65,536 bytes beyond the buffer. Ordinary 32-bit and 64-bit hosts are unaffected, but this contradicts prior claims that shipped defaults are safe.
