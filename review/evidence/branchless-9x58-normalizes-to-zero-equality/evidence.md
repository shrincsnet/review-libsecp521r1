# Recorded evidence — Rewrite 9x58 normalizes_to_zero equality tests without compiler-lowered branches

Question: Should the combined equality test at the end of 9x58 p521_fe_impl_normalizes_to_zero be rewritten with explicit branchless arithmetic so sh-elf-gcc and clang on 32-bit PowerPC do not emit secret-dependent branches?

## FND-273981 — sh-elf-gcc 13.2.0 lowers 9x58 p521_fe_impl_normalizes_to_zero equality terms to secret branches

- Severity: **low** · Reviews: 3
- Full record: [FND-273981](https://shrincs.review/findings/FND-273981/)

In rbitcoin-org/libsecp521r1 at 5576d1da, sh-elf-gcc 13.2.0 -m2a/-m4 (9x58) lowers the three C equality terms of p521_fe_impl_normalizes_to_zero (field_9x58_impl.h:156) to three secret-dependent branches at -O1..-Os; gcc-13/clang-18 x86-64 and clang-18 aarch64/armv7 are branchless.

### What is happening

This is about the libsecp521r1 reference implementation, not the SHRINCS specification itself. On SuperH the compiler turns those tests into jumps on input-derived limbs: sh-elf-gcc 13.2.0 (-m2a SH-2A, -m4 SH-4) with the 9x58 backend at -O1..-Os emits three conditional branches on (z1 == P521_FE_M), (t8 == P521_FE_TOPM) and (z0 == 0); at -O2..-Os these are cmp/eq and tst followed by bf.s (SH-2A) or bf (SH-4), at -O1 the first two invert to bt.s. The 21x25 twin on the same toolchains and x86-64/aarch64/armv7 builds have none.

### Why it matters

Yes. p521_fe_normalizes_to_zero and p521_fe_equal are used on secret-derived field elements in p521_fe_sqrt and group comparisons. On SH the executed path depends on whether limbs equal a constant, so timing, instruction count or power trace differs. As in the accepted AVR and SPARC findings, the conditions are rare, so this is a reduced security margin, not immediate key recovery.

## FND-183197 — Clang lowers 9x58 zero test line 156 to a branch on 32-bit PowerPC

- Severity: **low** · Reviews: 3
- Full record: [FND-183197](https://shrincs.review/findings/FND-183197/)

Ubuntu Clang 21.1.8 for 32-bit PowerPC without isel, with the forced int128_struct 9x58 backend, lowers field_9x58_impl.h:156 to crnor 20, 6, 2 plus data-dependent bc 12, 20 at -O2/-O3/-Os/-Oz; Thumb-1 Cortex-M0, x86-64, i686, ARMv7, RISC-V, AArch64 and all -O0/-O1 builds stay branchless.

### What is happening

This finding concerns the separate rbitcoin-org/libsecp521r1 library rather than SHRINCS itself. In `p521/src/field_9x58_impl.h`, lines 139–157, `p521_fe_impl_normalizes_to_zero` combines three equality tests with bitwise operators at line 156. When Ubuntu Clang 21.1.8 compiles the 9×58 backend for 32-bit PowerPC without `isel` at `-O2` through `-Oz`, line 156 becomes `crnor 20, 6, 2` plus a data-dependent conditional branch `bc 12, 20` over `li 3, 1`. The 21×25 twin at `p521/src/field_21x25_impl.h`, line 126, lowers the same way; that case is recorded separately.

### Why it matters

`p521_gej_add_ge` (`p521/src/group_impl.h`, lines 776 and 804) and `p521_ecmult_gen_blind` (`p521/src/ecmult_gen_impl.h`, line 151) call the zero test on secret field values, so the branch discloses whether a value is zero modulo p. Impact is low: it occurs only with Clang 21.1.8 on 32-bit PowerPC without `isel` at `-O2` and above, with the forced 128-bit-struct 9×58 backend. Thumb-1 Cortex-M0, x86-64, i686, ARMv7, RISC-V, AArch64, 64-bit PowerPC 9×58, `isel` PowerPC and all `-O0`/`-O1` builds stay branchless.
