# Recorded evidence — Remove comparison-derived flags and masks in scalar parse, half, csub and is_zero

Question: Should p521_scalar_half, p521_sc_csub_n, p521_scalar_is_zero and the set_b66 flag checks derive their masks and flags with arithmetic only, so compilers cannot lower them to secret-dependent branches?

## FND-277736 — msp430-elf-gcc 9.3.1 lowers p521_scalar_half parity mask and 64-bit adds to secret branches

- Severity: **medium** · Reviews: 3
- Full record: [FND-277736](https://shrincs.review/findings/FND-277736/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 (-O1..-Os; g2553/f5529, -mhwmult=f5series, -mlarge) lowers p521_scalar_half (scalar_impl.h:568-587) to 26/25/7 CMP.W branches (152 at -O3): 5 at line 570 test oddness, 18-19 are p521_u64_addc carries; avr-gcc 7.3.0, sh-elf, x86-64 show only loops.

### What is happening

This is about the libsecp521r1 reference implementation, not the SHRINCS specification itself. On 16-bit MSP430 the mask computation and the fallback are not branchless. msp430-elf-gcc 9.3.1.11 compiles line 570 into CMP.W #0 ... JNE sequences testing the parity-derived vodd words and carry fixups of the 64-bit negation, and lines 37-38 into CMP.W ... JLO carry tests; the wrapper holds 26/25/7 branches at -O1/-O2/-Os (152 at -O3), plus two loop branches.

### Why it matters

Yes. Two line-570 branches separate odd from even vodd, and the JLO branches depend on carries of secret scalar words, so the executed path varies with the secret input during constant-time scalar multiplication; x86-64, AVR and SH show only loop branches here.

## FND-280549 — msp430-elf-gcc 9.3.1.11 lowers the p521_sc_csub_n volatile vcond mask to secret branches

- Severity: **medium** · Reviews: 3
- Full record: [FND-280549](https://shrincs.review/findings/FND-280549/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 (-O1..-Os; g2553/f5529, -mhwmult=f5series, -mlarge) lowers the volatile vcond mask of p521_sc_csub_n (scalar_impl.h:89-102) to 10 CMP.W JNE/JLO branches at lines 92-100 on the cond words; avr-gcc 7.3.0, sh-elf and x86-64 emit none.

### What is happening

This is about the libsecp521r1 reference implementation, not the SHRINCS specification. On 16-bit MSP430, msp430-elf-gcc 9.3.1.11 does not keep the mask branch-free: it compiles line 92 into 16-bit compares and branches on the loaded vcond words. A wrapper calling only p521_sc_csub_n has 31, 30, 163 and 30 conditional branches at -O1, -O2, -O3 and -Os; 10 belong to the mask (5 at line 92 and 5 continuing at line 96 or 100), 19-20 to the p521_u64_subb borrows at lines 65-66, and the rest to the 9-limb loop.

### Why it matters

Yes. Some mask branches are CMP.W #0, Rx { JNE on a word of the volatile vcond: taken for cond = 1, not for cond = 0, so the executed path depends on the overflow bit of secret scalar limbs. avr-gcc 7.3.0, sh-elf-gcc 13.2.0 and x86-64 gcc-13/clang-18 emit no branch on cond here.

## FND-147798 — Clang lowers p521_scalar_is_zero inside p521_scalar_negate to a secret branch on 32-bit SPARC V8

- Severity: **low** · Reviews: 3
- Full record: [FND-147798](https://shrincs.review/findings/FND-147798/)

Under Debian Clang 19.1.7 targeting 32-bit SPARC V8 (-O1/-O2/-O3/-Os/-Oz), p521_scalar_is_zero (scalar_impl.h:486-494) lowers acc32 == 0 to a conditional branch before p521_scalar_negate's volatile store at line 524, affecting secret-key negation and ecmult_gen blinding.

### What is happening

This finding is about the external P-521 library, not SHRINCS. Because `p521_scalar_is_zero` evaluates `acc32 == 0` before `p521_scalar_negate` performs its volatile store, Debian Clang 19.1.7 targeting 32-bit SPARC V8 emits a secret-dependent conditional branch (`cmp` followed by `bne` or `be`) on `acc32 == 0` across every optimization level from `-O1` through `-Oz`.

### Why it matters

Secret-handling callers invoke `p521_scalar_negate` and `p521_scalar_is_zero` directly on secret keys and generator-blinding scalars, including `secp521r1_ec_seckey_negate` (`p521/src/p521_impl.h`, line 638) and `p521_ecmult_gen_blind` (`p521/src/ecmult_gen_impl.h`, line 163), breaking branchless execution on 32-bit SPARC V8 targets without conditional moves. Each branch exposes only whether the scalar is zero, with no key recovery demonstrated.

## FND-139327 — Clang lowers p521_scalar_set_b66 and p521_scalar_set_b66_seckey flag checks to secret branches

- Severity: **low** · Reviews: 3
- Full record: [FND-139327](https://shrincs.review/findings/FND-139327/)

Under default Ubuntu clang 21.1.8 builds, bitwise flag expressions in p521_scalar_set_b66 (scalar_impl.h:218) and p521_scalar_set_b66_seckey (lines 230-231) lower to secret-dependent branches on Cortex-M0, PowerPC32, and PowerPC64.

### What is happening

This finding concerns `libsecp521r1`, not SHRINCS itself. In `p521/src/scalar_impl.h`, `p521_scalar_set_b66` (line 218) computes `ov = (int)(hi != 0) | p521_sc_gte_n(w)` and `p521_scalar_set_b66_seckey` (lines 230 to 231) computes `valid = (int)(!overflow) & (int)(!p521_scalar_is_zero(r))` without volatile barriers. Under default builds with Clang 21.1.8, these expressions lower into secret-dependent conditional branches on Cortex-M0, PowerPC32, and 64-bit PowerPC64. Meanwhile, `p521_scalar_cmov` (lines 555 to 566) keeps its volatile-masked loop with no compiler conditional-move elision.

### Why it matters

Valid secret keys in `[1, n - 1]` take the same path at lines 218 and 230, so valid keys do not diverge from one another. However, these branches depart from the constant-time rejection contract by separating accepted keys from rejected inputs and separating the three invalid-key classes (`0`, `[n, 2^521 - 1]`, and `>= 2^521`) by control flow.
