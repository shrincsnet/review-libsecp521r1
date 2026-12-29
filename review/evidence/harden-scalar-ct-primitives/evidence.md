# Recorded evidence — Stop compilers lowering scalar subtract-with-borrow and conditional-move masks into secret branches

Question: Can p521_u64_subb and the p521_scalar_cmov mask derivation be rewritten so that clang on MIPS64 and msp430-gcc emit no branches on secret data?

## FND-158609 — clang for 64-bit MIPS-III lowers native-int128 p521_u64_subb to branches on secret scalar limbs

- Severity: **low** · Reviews: 3
- Full record: [FND-158609](https://shrincs.review/findings/FND-158609/)

Under Debian clang 14.0.6 for 64-bit MIPS-III (mips64, mips64el, n32), native-int128 p521_u64_subb (p521/src/scalar_impl.h:59-63) emits 13-22 secret bnez/beqz branches at -O2/-O3 across add, set_b66, wide, and mul; limbs 0-3 branch at 73.2%/23.3%/50.1%/31.9% on random keys.

### What is happening

When Debian clang 14.0.6 compiles `p521/src/secp521r1.c` for 64-bit MIPS-III (`mips64`, `mips64el`, `n32` with `-mips3`/`-march=mips3` for cores lacking `movn`/`movz` like R4000/Loongson-2E/2F), it lowers `p521_u64_subb` into `bnez`/`beqz` branches. At `-O2`, secret branches are 13/13 in `p521_scalar_add`, 16/18 in `set_b66`, 13/14 in `set_b66_wide`, and 13/19 in `scalar_mul`; at `-O3`, 15/15, 22/23, 13/13, and 13/19. At `-O1`/`-Os`, `p521_sc_gte_n` emits 2 secret branches; at `-Oz`, out-of-line `p521_sc_gte_n` and `p521_scalar_is_high` each emit a secret `beqz`. In `set_b66` (`-O2`), limbs 0–3 branch at 73.2%, 23.3%, 50.1%, and 31.9% on random keys (3.52 bits entropy). Controls (`-mips4`, `-mips64`, `-mips64r6`, `-DUSE_FORCE_WIDEMUL_INT64`) emit zero `p521_u64_subb` branches.

### Why it matters

Every Schnorr sign, adaptor presign/adapt/extract, HD private derivation, and generator blinding executes 13–22 secret-dependent branches on key and nonce words, leaking timing signals on MIPS-III cores.

## FND-276962 — msp430-elf-gcc 9.3.1 branches on the volatile vflag in p521_scalar_cmov mask

- Severity: **medium** · Reviews: 3
- Full record: [FND-276962](https://shrincs.review/findings/FND-276962/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 (-O1..-Os) lowers the mask0/mask1 derivation in p521_scalar_cmov (scalar_impl.h:561-562) to 10 CMP.W { JNE/JLO branches on the volatile flag; avr-gcc 7.3.0, gcc-13 x86-64 and clang 18 keep only the loop latch.

### What is happening

On 16-bit-int MSP430, `msp430-elf-gcc` 9.3.1.11 cannot subtract 64-bit values in one instruction. It lowers `vflag - 1` and `0 - vflag` to 16-bit limbs with `CMP.W` and `JNE`/`JLO` branches: 10 of the 11 conditional branches in a minimal 9-limb copy test the flag or its carry bytes, and the first, `CMP.W #0, R10 { JNE .L2`, is taken exactly when `flag != 0`. The volatile store and reload happen, but the arithmetic that follows still branches.

### Why it matters

Yes. `ok` depends on the secret scalars `s`, `z` and `t` at lines 309-323 and is declassified only at line 329, after this call. An observer of instructions or timing learns whether `ok` is zero (`flag` is 0 or 1). The selected scalar is still correct; no key recovery is claimed.
