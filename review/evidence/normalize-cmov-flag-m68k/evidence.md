# Recorded evidence — Normalize comparison results to 0/1 before they reach cmov mask arithmetic

Question: Should the field and scalar cmov helpers mask their flag argument to 0/1 so a backend that returns 255 for a true comparison cannot corrupt the result?

## FND-358552 — clang-18 18.1.3 --target=m68k: p521_ecmult_const_table_get passes flag 255 to p521_fe_impl_cmov

- Severity: **low** · Reviews: 3
- Full record: [FND-358552](https://shrincs.review/findings/FND-358552/)

In libsecp521r1 at 5576d1da, clang-18 18.1.3 --target=m68k compiles (int)(m == index) at ecmult_const_impl.h:52-53 to seq and and #255; p521_ecmult_const_table_get passes flag 255 to p521_fe_impl_cmov, whose mask0 becomes 254, so table selection returns bit-mixed coordinates for index 1..15.

### What is happening

Compiled by clang-18 18.1.3 --target=m68k at -O1/-O2/-O3 (VERIFY off), the
comparison (int)(m == index) becomes seq then and #255, so a matching index
passes flag 255, not 1. mask0 becomes 254 and mask1 becomes ~254, so the
selected limb is (pre[0].limb & 0xFE) | (pre[index].limb & ~0xFE): a
bit-mixed value. Emulated, index 0 returns pre[0] correctly while index 1,
2, 5 and 15 return coordinates that differ from pre[index] in all limbs.

### Why it matters

p521_ecmult_const calls table_get for every 5-bit digit (lines 103 and 112),
so on this build the constant-time multiplication selects corrupted
coordinates for any digit with index 1..15, where the source expects
pre[index]. The comparison is the table scan itself, not the is_high borrow
reported separately.

## FND-357452 — clang-18 18.1.3 --target=m68k returns 255 from boolean int results and corrupts p521_scalar_cond_negate

- Severity: **low** · Reviews: 3
- Full record: [FND-357452](https://shrincs.review/findings/FND-357452/)

In libsecp521r1 at 5576d1da, clang-18 18.1.3 --target=m68k compiles int-valued comparisons to scs/seq plus and #255, so p521_scalar_is_high returns 255; ecdsa_impl.h:206 passes that to p521_scalar_cond_negate, whose flag mask becomes 254 and yields a mixed scalar.

### What is happening

This finding is about libsecp521r1, not SHRINCS itself. Under clang-18 18.1.3
--target=m68k at -O0, -O1 and -O2 every int-valued comparison is compiled to
Scc followed by and.l #255: Scc writes 0xFF for true, so the returned int is
255 instead of 1. p521_scalar_is_high ends in slt plus and #255;
is_zero, is_one and eq take the same shape. Passing 255 to cond_negate makes
cmov's mask0 254 and mixes bits of r and neg. Emulating the compiled
is_high-then-cond_negate harness on s = n-1 returns h = 255 and a scalar with
limbs 0xfe00000000000000... instead of 1; gcc-13 and clang-18 x86-64 return
h = 1 and 1.

### Why it matters

ECDSA signing (ecdsa_impl.h:205-208) gets a wrong s whenever is_high is true
(high-s signatures), and *recid is XORed with 255. The boolean truth value is
right, so only the numeric use is affected.
