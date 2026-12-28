# Recorded evidence — Make carry and borrow helpers branch-free on all compilers and targets

Question: Should p521_u64_addc, p521_u64_subb and p521_u64_add3 (including the 32-bit and 16-bit fallbacks and the native-int128 paths) extract carries and borrows with pure bitwise masks so no compiler can turn them into branches on secret limbs?

## FND-223755 — OpenRISC GCC lowers p521_u64_add3 fallback to secret carry branches

- Severity: **medium** · Reviews: 3
- Full record: [FND-223755](https://shrincs.review/findings/FND-223755/)

For 32-bit OpenRISC 1000, or1k-elf-gcc 14.2.0 lowers p521_u64_add3's 32-bit fallback at scalar_impl.h lines 51-52 to l.sfltu/l.bf carry branches; qemu-or1k shows 54/52/50 instructions and 0/2/4 taken branches for three inputs.

### What is happening

This is not about the SHRINCS document itself but about the libsecp521r1 implementation it uses. Compiling p521/src/scalar_impl.h for 32-bit OpenRISC 1000 with or1k-elf-gcc 14.2.0, at -O1, -O2, -O3 and -Os, lowers the additions inside the p521_u64_add3 fallback at lines 51-52 into l.sfltu compare and l.bf branch pairs. Each branch skips a one-instruction constant assignment when a 32-bit partial sum carries, so control flow depends on the secret operands.

### Why it matters

An OpenRISC build used for signing would execute a different instruction sequence and a different branch count for different secret scalar values in p521_mul_acc and p521_scalar_set_b66_wide. In execution of the helper under qemu-or1k, three inputs took zero, two, or four of the five carry branches and executed 54, 52, or 50 instructions, so secret scalar words affect timing on this target.

## FND-225074 — clang for AVR compiles p521_u64_subb into branches on secret scalar words; at -O1 the cycle count follows them

- Severity: **medium** · Reviews: 3
- Full record: [FND-225074](https://shrincs.review/findings/FND-225074/)

On AVR, clang 18 and 22 turn the low-half borrow of p521_u64_subb into a brlo/brsh on secret scalar words in p521_sc_gte_n and the inlined scalar add, mul and parse functions. Paths leak 3-4 bits per call; at -O1 the cycle count does too.

### What is happening

Built for an 8-bit AVR with clang at -O1 to -Os, the borrow of the low 32-bit half becomes a conditional jump whose direction is a comparison of a secret scalar word with the group order. At -O1 the two directions take different cycle counts.

### Why it matters

Every key check, key parse, addition and multiplication of a secret scalar takes one of 16 or 32 instruction paths chosen by the secret, about three to four bits per call. At -O1 the total time reveals how many words borrowed. No key recovery is shown.

## FND-276724 — msp430-elf-gcc 9.3.1 lowers the p521_u64_subb borrow extraction to 19 secret branches

- Severity: **medium** · Reviews: 3
- Full record: [FND-276724](https://shrincs.review/findings/FND-276724/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 (-O1..-Os) lowers the 32-bit-half fallback of p521_u64_subb (scalar_impl.h:65-68) to 19 CMP.W { JLO/JNE branches on secret words; avr-gcc 7.3.0, gcc-13 x86-64 and sh-elf-gcc emit none.

### What is happening

`msp430-elf-gcc` 9.3.1.11 on 16-bit-int MSP430 has no 64-bit subtract and lowers the subtraction word by word: after `SUB.W` it sets a byte register to 1, compares the difference with the minuend (`CMP.W R14, R8`) and jumps (`JLO`, or `JNE` at -O2 to -Os) to clear it. The helper has 19 conditional branches per inlined call at -O1 to -Os, and a minimal helper of lines 65-68 alone has the same 19 at every level. `p521_sc_gte_n` has 21/20, `p521_sc_csub_n` 31/30 and `p521_scalar_is_high` 21/20 branches at -O1/-O2; at -Os the out-of-line helper is called in a loop.

### Why it matters

Yes. The words come from secret scalars: `p521_sc_gte_n` and `p521_sc_csub_n` run on key or product words (lines 203-204, 218, 262-263, 283-284, 323-324), and `p521_scalar_is_high` and `p521_scalar_negate` use the borrow directly (lines 518, 531). An observer of instructions or timing sees each 16-bit borrow; the value is still correct and no key recovery is claimed.

## FND-278871 — msp430-elf-gcc 9.3.1.11 lowers the 32-bit-half p521_u64_addc/add3 carries to secret branches

- Severity: **medium** · Reviews: 3
- Full record: [FND-278871](https://shrincs.review/findings/FND-278871/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 (-O1..-Os) lowers the 32-bit-half branch of p521_u64_addc and p521_u64_add3 (scalar_impl.h:31-56), taken under SECP256K1_INT128_STRUCT and default non-INT128 builds, to 20/18 and 24/22 CMP.W { JLO branches; avr, sh, x86 and clang emit none.

### What is happening

This is about the libsecp521r1 reference implementation. In the struct-emulated configuration, and equally the default `SECP256K1_WIDEMUL_INT64` of a 16-bit-int target, both helpers compile the 32-bit-half branch and never call the struct int128 code. msp430-elf-gcc 9.3.1.11 lowers it to `CMP.W ... { JLO` branches on 16-bit word carries: 20 branches at -O1 and 18 at -O2/-O3/-Os in `p521_u64_addc`, 24 at -O1 and 22 at -O2/-O3/-Os in `p521_u64_add3`; the branch direction is the carry of a sum of secret operand words.

### Why it matters

Yes. `p521_scalar_add` (L259), `p521_scalar_cadd_bit` (L280), `p521_scalar_half` (L577), `p521_scalar_set_b66_wide` (L192, L198) and `p521_mul_acc` (L137, L143) call these helpers on secret scalar words, so the executed path of scalar operations on msp430-elf-gcc 9.3.1.11 builds depends on secret bits. avr-gcc 7.3.0, sh-elf-gcc 13.2.0, gcc-13 x86-64 and clang-18 targets emit no such branch.

## FND-282117 — msp430-elf-gcc 9.3.1.11 lowers p521_mul_acc multiply and add chains to secret branches

- Severity: **medium** · Reviews: 3
- Full record: [FND-282117](https://shrincs.review/findings/FND-282117/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 (-O1..-Os) lowers p521_mul_acc to 73/69/69/66 CMP.W branches: 35-38 add3 carries at 51-52, 23-24 p521_mul64 fallback carries at 122-124 and 5 at line 139 on secret limbs; loops only on public an/bn; x86, avr, sh, clang emit loops only.

### What is happening

On 16-bit MSP430, msp430-elf-gcc 9.3.1.11 compiles the fixed an * bn + tail iteration schedule with loop branches only on the public an, bn and acc_len at lines 132, 134 and 141, but the body is not branch-free: a wrapper holding p521_mul_acc has 73, 69, 69 and 66 conditional branches at -O1, -O2, -O3 and -Os. 35-38 are p521_u64_add3 carries at lines 51-52, 23-24 are p521_mul64 32-bit-fallback carries at lines 122 and 124, and 5 are carry = hi + cout at line 139.

### Why it matters

Yes. At line 122 the code is MOV.W 48(R1), R8; ADD.W R12, R8; CMP.W R12, R8 { JLO on a product word of secret a[i] and b[j], so the taken path follows secret limb values. The x86-64, aarch64, ARM, wasm32, ppc32, sh-elf and avr controls emit only loop branches.

## FND-139340 — Clang lowers 64-bit native-int128 p521_u64_addc and p521_u64_subb to secret branches on s390x and powerpc64

- Severity: **low** · Reviews: 3
- Full record: [FND-139340](https://shrincs.review/findings/FND-139340/)

Under default 64-bit native-int128 builds with Ubuntu clang 21.1.8, p521_u64_addc (scalar_impl.h:31-35) and native p521_u64_subb (lines 59-63) lower to secret-dependent branches across p521_scalar_add, p521_scalar_half, and secp521r1_schnorrsig_sign on s390x and powerpc64.

### What is happening

This finding concerns `libsecp521r1`, not SHRINCS itself. Under default 64-bit Clang 21.1.8 builds, LLVM lowers native 128-bit `p521_u64_addc` (lines 31 to 35) and `p521_u64_subb` (lines 59 to 63) into secret-dependent branches on `s390x` and big-endian `powerpc64`. On `s390x` at `-O2`, `p521_scalar_add` and `secp521r1_schnorrsig_sign` each emit one `p521_u64_addc` carry branch plus thirteen `p521_u64_subb` borrow branches, and `p521_scalar_half` branches on carry only for odd scalars. On big-endian `powerpc64` at `-O2`, `p521_u64_subb` emits three borrow branches inside `p521_scalar_add`, `p521_scalar_mul`, and private-key tweak helpers.

### Why it matters

Common 64-bit targets (`x86_64`, `aarch64`, `riscv64`, `ppc64le`) are unaffected. However, default 64-bit `s390x` and big-endian `powerpc64` builds with Clang 21.1.8 branch on secret carry and borrow bits during scalar addition, halving, key tweaking, and Schnorr signing.

## FND-157627 — clang for SPARC V8 compiles p521_u64_subb in p521_sc_gte_n into branches on secret key and nonce words

- Severity: **low** · Reviews: 2
- Full record: [FND-157627](https://shrincs.review/findings/FND-157627/)

Under Debian clang 14.0.6 targeting SPARC V8 (default or -mcpu=leon3) at -O2/-O3, p521_u64_subb in p521_sc_gte_n emits 15-21 secret branches (bcs, bne, be, bcc) across set_b66, set_b66_wide, add, and mul (54-97% taken on random keys); -mcpu=v9 emits movcs/move.

### What is happening

When Debian clang 14.0.6 compiles `p521/src/secp521r1.c` for 32-bit SPARC V8 (`--target=sparc-linux-gnu` or `-mcpu=leon3`), it lowers `p521_sc_gte_n` borrow checks to `cmp` plus conditional branches (`bcs`, `bne`, `be`, `bcc`). At `-O2` (and `leon3 -O2`), counts are 17 in `set_b66` (15 secret), 16 in `set_b66_wide` (15 secret), 16 in `scalar_add` (15 secret), and 15 in `scalar_mul`. At `-O3` they reach 22, 21, 21, and 21; at `-O1` 6, 8, 6, and 9; at `-Os` `p521_sc_gte_n` stays out-of-line with 4 branches. On random keys in `set_b66` at `-O2`, limbs 0–3 take `bcs` 56.8%, 54.2%, 96.5%, and 74.7% of the time. Compiling with `-mcpu=v9 -O2` emits predicated `movcs`/`move` instead.

### Why it matters

Every Schnorr sign, adaptor presign or adapt, HD derivation, and generator blinding executes these secret-dependent branches on key and nonce words, leaking timing and branch-predictor signals that break constant-time guarantees on SPARC V8 cores such as LEON3.

## FND-158108 — clang for RISC-V 64 lowers native-int128 p521_u64_subb to secret branches

- Severity: **low** · Reviews: 2
- Full record: [FND-158108](https://shrincs.review/findings/FND-158108/)

Under Debian clang 14.0.6 for RISC-V 64 (rv64gc, rv64imac, rv64i) across -O1..-Oz, native-int128 p521_u64_subb (p521/src/scalar_impl.h:59-63) in p521_sc_gte_n and p521_scalar_is_high emits bgeu/bltu branches (8, 8, 8, 5 in add/set_b66/wide/mul at -O2); gcc and int64 emit 0.

### What is happening

When Debian clang 14.0.6 compiles `p521/src/secp521r1.c` for RISC-V 64 (`rv64gc`, `rv64imac`, `rv64i`), it lowers borrow propagation in `p521_u64_subb` to `bgeu`/`bltu` branches that skip loading and comparing the next limb on `n[i] + borrow_in` wraparound (or `a->d[i] + borrow_in` in `p521_scalar_is_high`). At `-O2`, `add`, `set_b66`, `wide`, and `mul` emit 8, 8, 8, and 5 unsigned branches; at `-O3`, 9, 8, 9, and 8; at `-O1`/`-Os`, loop-bodied `bgeu`/`bltu` plus `beqz`; at `-Oz`, out-of-line `p521_sc_gte_n` and `p521_scalar_is_high` emit `bgeu`. GCC 12.2.0 (`rv64gc -O2`) and clang `-DUSE_FORCE_WIDEMUL_INT64` emit 0.

### Why it matters

Every Schnorr sign, adaptor operation, HD derivation, and generator blinding executes these secret-dependent branches. While random keys stay on one branch side for limbs 5–7, boundary inputs (such as `n - 1` vs `n` or chosen tweaks crossing `borrow_4 = 0`) flip control flow deterministically, violating constant-time claims.
