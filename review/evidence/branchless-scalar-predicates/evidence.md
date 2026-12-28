# Recorded evidence — Compute scalar zero/one/equality tests and sign returns without branches

Question: Should p521_scalar_is_zero, is_one, eq, negate, cond_negate and set_b66 build their results from mask arithmetic so no compiler turns them into branches on secret data?

## FND-174320 — AVR avr-gcc 14 lowers p521_scalar_cond_negate, negate, and is_zero to timing-leaking branches on atmega2560

- Severity: **low** · Reviews: 3
- Full record: [FND-174320](https://shrincs.review/findings/FND-174320/)

In libsecp521r1, avr-gcc 14.2.0 on hardware-MUL atmega2560 (-O1..-Os) lowers == 0 checks in p521_scalar_cond_negate, negate, is_zero, and eq to 2-insn brne/breq .+4 branches, proving live 1..3-cycle timing leaks, 2..4-insn spreads, and 4/4 / 2/2 traces vs 0 and 1/2 in scalar_cmov.

### What is happening

This finding is about `libsecp521r1` compiled with `avr-gcc` 14.2.0 even for AVR microcontrollers with hardware `MUL` (`atmega2560`). Because 8-bit AVR has no conditional-set instruction and returns 16-bit `int` values in register pairs, `avr-gcc` lowers these `== 0` tests at `-O1` through `-Os` into `brne .+4` or `breq .+4` branches that skip two `ldi` instructions (2 cycles taken versus 3 cycles not-taken).

### Why it matters

Yes. Secret signing parity adjustments and secret scalar checks invoke `p521_scalar_cond_negate`, `p521_scalar_negate`, `p521_scalar_is_zero`, and `p521_scalar_eq`. In live cycle-accurate `atmega2560` simulation across all four optimization levels, every one of these four functions exhibits a real deterministic hardware clock-cycle timing leak (1 to 3 cycles), a 2-to-4 instruction spread, and 100% distinct execution traces, whereas `p521_scalar_cmov` has zero cycle spread and one identical trace.

## FND-289979 — avr-gcc 7.3.0 lowers the p521_scalar_negate zero test to a secret brne on AVR

- Severity: **low** · Reviews: 3
- Full record: [FND-289979](https://shrincs.review/findings/FND-289979/)

In libsecp521r1 at 5576d1da, avr-gcc 7.3.0 on atmega328p/atmega2560 lowers the p521_scalar_is_zero acc32 == 0 return inside p521_scalar_negate (scalar_impl.h:486-494, 523-535) to one secret brne at -O1/-O2/-O3/-Os; sh-elf 13.2.0, gcc-13 and clang-18 compute it branchlessly.

### What is happening

With `avr-gcc 7.3.0` at `-O1`, `-O2` and `-Os` the probed wrapper has 3 conditional branches: two public pointer loop latches and one secret `brne .L3` after `or r8,r9; or r8,r10; or r8,r11` folding `acc32`. `-O3` unrolls both loops and leaves only that `brne`. The count is the same on atmega328p and atmega2560 and with or without `-DUSE_FORCE_WIDEMUL_INT128_STRUCT`. `p521_u64_subb` and the rest of the function stay branchless (`sbc`/`sbci`).

### Why it matters

`p521_scalar_negate` runs on secret scalars through `p521_scalar_cond_negate` (L540), `secp521r1_ec_seckey_negate` (`p521_impl.h` L638), the `ecmult_gen` blinding update (`ecmult_gen_impl.h` L163) and the adaptor path (`main_impl.h` L307). A branch on the zero test reveals whether the scalar is zero; computed scalars are unchanged.

## FND-290134 — avr-gcc 7.3.0 branches on p521_scalar_cond_negate flag sign and zero test

- Severity: **low** · Reviews: 3
- Full record: [FND-290134](https://shrincs.review/findings/FND-290134/)

In libsecp521r1 at 5576d1da, avr-gcc 7.3.0 on atmega328p/atmega2560 lowers p521_scalar_cond_negate (scalar_impl.h:537-544) to 6 branches at -O1/-O2/-Os and 3 at -O3; two are secret: the inlined is_zero acc32 == 0 test and the return sign 2 * (flag == 0) - 1; gcc-13 and clang-18 have none.

### What is happening

On atmega328p and atmega2560, avr-gcc 7.3.0 at -O1/-O2/-Os emits 6 conditional branches, 4 public loop latches and 2 secret: `brne` after the OR of the nine limbs (the `acc32 == 0` zero test) and `brne` after `or r30,r31` (the returned sign from `flag == 0`). -O3 unrolls the loops and leaves those two plus the clear-loop latch. `p521_scalar_cmov`'s mask stays branchless.

### Why it matters

ECDSA signing calls `p521_scalar_cond_negate` at `p521/src/ecdsa_impl.h` L205-206 with `high = p521_scalar_is_high(sigs)`, a bit derived from the secret nonce and signature. The branches reveal whether the scalar is zero and the value of `flag`; results are unchanged. At source level `flag` outside `{0,1}` is not normalized.

## FND-290867 — avr-gcc 7.3.0 lowers the p521_scalar_is_one equality to a secret __cmpdi2_s8 breq

- Severity: **low** · Reviews: 3
- Full record: [FND-290867](https://shrincs.review/findings/FND-290867/)

In libsecp521r1 at 5576d1da, avr-gcc 7.3.0 atmega328p/atmega2560 lowers p521_scalar_is_one (scalar_impl.h:496-503) to call __cmpdi2_s8 followed by a secret breq at -O1/-O2/-O3/-Os (2 branches at -O1/-O2/-Os including the loop latch, 1 at -O3); gcc-13 x86-64 and clang-18, or1k/sh/msp430 also branch.

### What is happening

With avr-gcc 7.3.0 for ATmega328P/ATmega2560 the probed wrapper has 2 branches at -O1, -O2 and -Os and 1 at -O3. The equality is a libgcc call plus `breq`: `call __cmpdi2_s8; breq .L3; ldi r31,0; ldi r30,0; .L3: movw r24,r30`, so the return value 0/1 is selected by a branch on the Z flag of the cp/cpc chain over the secret limbs. The other branch at -O1/-O2/-Os is the public pointer loop latch `brne .L2`. libgcc `__cmpdi2_s8` itself is branchless. gcc-13 x86-64 uses `sete` and clang-18 has 0; or1k, SH and msp430 also branch.

### Why it matters

In the pinned tree `p521_scalar_is_one` is called only from tests (`tests.c` L291, 311, 313, 379; `tests_exhaustive_order_impl.h` L86, 102), so the deviation is in the scalar comparison helper itself; results are unchanged, so the impact is a reduced security margin.

## FND-291312 — avr-gcc 7.3.0 lowers p521_scalar_eq to __cmpdi2_s8 plus a secret breq

- Severity: **low** · Reviews: 3
- Full record: [FND-291312](https://shrincs.review/findings/FND-291312/)

In libsecp521r1 at 5576d1da, avr-gcc 7.3.0 atmega328p/atmega2560 lowers p521_scalar_eq (scalar_impl.h:546-552) to call __cmpdi2_s8 plus a secret breq at -O1/-O2/-O3/-Os (2 branches at -O1/-O2/-Os incl. the loop latch, 1 at -O3); gcc-13/clang-18 compute it branchlessly; or1k/sh/msp430 also branch.

### What is happening

With avr-gcc 7.3.0 for ATmega328P/ATmega2560 the probed wrapper has 2 branches at -O1, -O2 and -Os and 1 at -O3. The equality is a libgcc call plus `breq`: `ldi r30, lo8(1); ldi r31, 0; ldi r26, 0; call __cmpdi2_s8; breq .L3; ldi r31,0; ldi r30,0; .L3: movw r24,r30`, so the return value 0/1 is selected by a branch on the Z flag of the cp/cpc chain over the accumulated secret XOR-OR. The other branch at -O1/-O2/-Os is the public pointer loop latch `brne .L2`. libgcc `__cmpdi2_s8` itself is branchless. gcc-13 x86-64 uses `sete` and clang-18 is branchless at -O2/-O3; or1k, SH and msp430 also branch.

### Why it matters

In the pinned tree `p521_scalar_eq` is called from `p521_scalar_half_gcd` (`scalar_impl.h` L873), reached from the Schnorr verification equation `p521_impl.h` L868, from `ecdsa_impl.h` L160 under `EXHAUSTIVE_TEST_ORDER`, and from `tests.c` (10 calls, first at L269); those paths carry verification data, so the deviation is in the scalar comparison helper itself; results are unchanged, so the impact is a reduced security margin.

## FND-294359 — or1k-elf-gcc 13.2.0 lowers the p521_scalar_is_one equality test to a secret l.sfeq+l.bf branch

- Severity: **low** · Reviews: 2
- Full record: [FND-294359](https://shrincs.review/findings/FND-294359/)

In libsecp521r1 at 5576d1da, or1k-elf-gcc 13.2.0 default lowers p521_scalar_is_one (scalar_impl.h:496-503) acc == 0 to a secret l.sfeq+l.bf at -O1..-Os (2 body branches at -O1/-O2/-Os, 1 at -O3); -mcmov gives l.cmov; gcc-13/clang-18 0 branches with sete, sh-elf movt.

### What is happening

or1k-elf-gcc 13.2.0 default flags lower the acc == 0 test to l.sfeq followed by l.bf at -O1, -O2, -O3 and -Os. At -O2 the body has two branches: the public nine-limb loop latch and the secret compare l.sfeq r19, r17; l.bf .L114 (r17 = 0); at -O3 only the secret branch remains. With -mcmov the compare feeds l.cmov; -mhard-mul -O2 keeps two branches. Built with gcc-13 and clang-18 x86-64 or sh-elf -m2a/-m4 the equality is branchless (sete, tst/movt); avr-gcc 7.3.0 and msp430-elf-gcc 9.3.1.11 also branch.

### Why it matters

p521_scalar_is_one has no production caller: it appears only in tests.c lines 291, 311 and 313 and tests_exhaustive_order_impl.h lines 86 and 102, plus the declaration at scalar.h line 43. On this compiler an observer of the helper learns whether the scalar equals one from the l.sfeq/l.bf sequence; the return value is unchanged.

## FND-294350 — or1k-elf-gcc 13.2.0 lowers 21x25 p521_scalar_set_b66 (hi != 0) to a secret l.bf branch

- Severity: **low** · Reviews: 3
- Full record: [FND-294350](https://shrincs.review/findings/FND-294350/)

In libsecp521r1 at 5576d1da, or1k-elf-gcc 13.2.0 default 21x25 lowers the line 218 (hi != 0) term of p521_scalar_set_b66 (scalar_impl.h:209-224) to an l.sfne+l.bnf branch at -O1/-O2/-O3/-Os (22/22/132/22 body branches); -mcmov gives l.cmov; gcc-13/clang-18 x86-64 and sh-elf stay branchless on hi.

### What is happening

or1k-elf-gcc 13.2.0 default flags (no -mcmov) lower line 218 to l.sfne on hi plus l.bnf/l.bf at every level: l.sfne r24, r26 (-O1), l.sfne r28, r26 (-O2), l.sfne r16, r18 (-Os), l.sfne r26, r14 (-O3). The body has 22/22/132/22 branches. With -mcmov the compares feed l.cmov and only loop and pointer branches remain (6/6/1/6). A minimal (int)(!overflow) probe branches at every level. gcc 13.3 and clang 18 on x86-64 and sh-elf 13.2.0 materialise the same expression without a branch on hi.

### Why it matters

p521_scalar_set_b66 parses secret inputs through p521_scalar_set_b66_seckey (p521_impl.h lines 595, 603; hd/main_impl.h line 92; silentpayments/main_impl.h lines 584, 589) and directly at silentpayments/main_impl.h line 683. An observer learns whether the top 7 input bits are zero; computed values are unchanged, a reduced security margin on the paths listed in p521/README.md lines 65-71.

## FND-280750 — msp430-elf-gcc 9.3.1.11 lowers p521_scalar_cond_negate to branches on the secret flag

- Severity: **low** · Reviews: 3
- Full record: [FND-280750](https://shrincs.review/findings/FND-280750/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 (-O1..-Os; g2553/f5529, -mhwmult=f5series, -mlarge) compiles p521_scalar_cond_negate (scalar_impl.h:537-544) to 39/38/148/38 branches: 1 at line 543 (CMP.W #0, flag { JEQ), 10 at 561-562, 5 at 525, 19-20 at 65-66.

### What is happening

This is about the libsecp521r1 reference implementation, not the SHRINCS specification. On 16-bit MSP430, msp430-elf-gcc 9.3.1.11 lowers line 543 to CMP.W #0, flag { JEQ, taken when flag == 0. A wrapper calling only p521_scalar_cond_negate has 39, 38, 148 and 38 conditional branches at -O1, -O2, -O3 and -Os: 1 at line 543, 10 at lines 561-562 and 5 at line 525 from the inlined volatile masks, 19-20 at lines 65-66 (p521_u64_subb borrows), and loop compares.

### Why it matters

Yes. The branch at line 543 is taken for flag == 0 and not for flag == 1, so the executed path depends on the secret flag the harness passes. On x86-64 gcc-13 -O2 only the three loop branches remain and clang-18 -O2 emits none.

## FND-289397 — or1k-elf-gcc 13.2.0 branches in p521_scalar_cond_negate on flag and borrows

- Severity: **low** · Reviews: 2
- Full record: [FND-289397](https://shrincs.review/findings/FND-289397/)

In libsecp521r1 at 5576d1da, or1k-elf-gcc 13.2.0 lowers p521_scalar_cond_negate (scalar_impl.h:537-544) to 12 branches at -O1/-O2/-Os (9 secret: zero test, borrows, cmov flag, return sign), 31 at -O3; -mcmov leaves the return sign; msp430 38.

### What is happening

With `or1k-elf-gcc 13.2.0` at `-O1`, `-O2` and `-Os` the probed wrapper has 12 conditional branches: three public loop latches and nine on secret data (zero test, 32-bit-half borrows, the volatile cmov flag mask, and the returned sign). `-O3` gives 31. The default `21x25` build has the same counts; `-mcmov` leaves the return-sign compare.

### Why it matters

The production caller is ECDSA signing, which passes `high = p521_scalar_is_high(sigs)` as flag (`ecdsa_impl.h` L204-206). A branch on the zero test, borrow bits, flag mask or return sign reveals properties of the secret scalar and of flag; computed scalars and the returned sign are unchanged.
