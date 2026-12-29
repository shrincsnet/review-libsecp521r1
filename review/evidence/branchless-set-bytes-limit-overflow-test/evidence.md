# Recorded evidence — Make the overflow test in fe set_bytes_limit branchless on all compilers

Question: Should p521_fe_impl_set_bytes_limit compute its overflow and equality predicates with arithmetic that compilers cannot lower to secret-dependent branches?

## FND-298636 — clang-18 18.1.3 for AVR lowers the 21x25 p521_fe_impl_set_bytes_limit overflow test to secret branches

- Severity: **low** · Reviews: 3
- Full record: [FND-298636](https://shrincs.review/findings/FND-298636/)

In libsecp521r1 at 5576d1da, clang-18 18.1.3 --target=avr on the default 21x25 field lowers p521_fe_impl_set_bytes_limit line 196 overflow equality terms to two secret brne plus a brlo at -O1..-Oz (field_21x25_impl.h:196); x86-64 branchless.

### What is happening

On clang 18.1.3 --target=avr with the default 21x25 backend (AVR 16-bit SIZE_MAX selects SECP256K1_WIDEMUL_INT64, src/util.h:335-343), the noinline wrapper has 13/12/12/13/11 branches at -O1/-O2/-O3/-Os/-Oz on ATmega328P and ATmega2560: brne on all == P521_FE_M (col 53), brne on r->n[20] == P521_FE_TOPM (col 84) and brlo on (a[0] >> 1) != 0 (col 34, cpi 2 then brlo), all at field_21x25_impl.h:196; the rest are the fixed unpack loops (169-179) and the line-195 latch. At -O0 the impl body has brne 196:34, breq 196:53, breq 196:84 and breq 197:12. Controls at -O2: clang-18 x86-64 8 branches, gcc-13 x86-64 8, none at line 196; avr-gcc 7.3.0 21x25 9/8/8/7 at -O1..-Os.

### Why it matters

README.md:65-71 lists constant-time secret paths and the pin has constant_time_claim: true; the branches disclose a[0] > 1, all == P521_FE_M and r->n[20] == P521_FE_TOPM for a parsed coordinate. Returns are unchanged and production callers pass public encodings, so impact is defence-in-depth and the broken constant-time contract.

## FND-148242 — Clang lowers 21x25 p521_fe_impl_set_bytes_limit to data-dependent branches on Cortex-M0 and PowerPC32

- Severity: **low** · Reviews: 3
- Full record: [FND-148242](https://shrincs.review/findings/FND-148242/)

Under Ubuntu clang 21.1.8 (-O1..-Oz), 21x25 p521_fe_impl_set_bytes_limit (field_21x25_impl.h:191-198) lowers L196-197 to blo on Cortex-M0 (splitting ok==0 inputs x=p vs x>=2^521) and bc 12, 20 on PPC32 without isel, violating ctime_tests.c:73-90.

### What is happening

Line 196 computes `overflow = (int)((a[0] >> 1) != 0) | ((int)(all == P521_FE_M) & (int)(r->n[20] == P521_FE_TOPM));` and returns `!overflow` without a `volatile` barrier. Under Ubuntu Clang 21.1.8 (`-O1`..`-Oz`), this lowers to conditional branches on two 32-bit targets: `cmp r0, #2; blo` on ARM Cortex-M0 (splitting even rejected `ok == 0` inputs `x = p` vs `x >= 2^521`), and `crorc 20, 2, 4; bc 12, 20` on 32-bit PowerPC without `isel`. Auto-vectorization on x86-64 AVX2/AVX-512 and AArch64 NEON/SVE introduces no secret branches or variable-mask blends.

### Why it matters

The branches violate `p521/src/ctime_tests.c:73-90` on affected 32-bit Clang builds and are called directly by eight functions in `p521/src/secp521r1.c`. Impact is low because x86-64, AArch64, Cortex-M3, 64-bit `9x58`, GCC, and PowerPC `-mcpu=e500` stay branchless, and callers mostly pass public bytes.

## FND-273292 — AVR, SH and MSP430 GCC lower p521_fe_impl_set_bytes_limit equality terms to secret branches

- Severity: **low** · Reviews: 3
- Full record: [FND-273292](https://shrincs.review/findings/FND-273292/)

In rbitcoin-org/libsecp521r1 at 5576d1da, avr-gcc 7.3.0 (ATmega328P, 21x25), sh-elf-gcc 13.2.0 -m2a/-m4 and msp430-elf-gcc 9.3.1.11 (9x58) lower the C equality terms of p521_fe_impl_set_bytes_limit (field_9x58_impl.h:269, field_21x25_impl.h:196) to secret-dependent branches; x86-64 stays branchless.

### What is happening

This is about the libsecp521r1 reference implementation, not the SHRINCS specification itself. On three targets the compiler turns those tests into conditional jumps on input-derived values: avr-gcc 7.3.0 for ATmega328P at -O0 to -Os emits breq and brne on the comparisons; sh-elf-gcc 13.2.0 for SH-2A and SH-4 with the 9x58 backend emits cmp/eq followed by bf.s or bf; msp430-elf-gcc 9.3.1.11 with 9x58 emits fifteen branches, five per 64-bit comparison. The constant-time test in p521/src/ctime_tests.c lines 73-90 treats this function as constant-time, so these branches contradict that.

### Why it matters

Yes. The function is the documented constant-time 66-byte parser, aliased to p521_fe_set_bytes_limit in release builds. Current callers pass public point coordinates, but the test marks the input undefined before the call, so a build for one of these targets would fail it, and a future secret caller would expose the equality results through timing.
