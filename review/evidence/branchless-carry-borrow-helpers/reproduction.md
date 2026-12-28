# Reproduction — Make carry and borrow helpers branch-free on all compilers and targets

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/README.md`
- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:28-30` — FND-223755
- `p521/src/scalar_impl.h:50-55` — FND-223755
- `p521/src/scalar_impl.h:130-149` — FND-223755
- `p521/src/scalar_impl.h:187-201` — FND-223755
- `src/util.h:315-344` — FND-223755
- `p521/README.md:65-71` — FND-223755
- `p521/src/scalar_impl.h:65-68` (`p521_u64_subb`) — FND-225074
- `p521/src/scalar_impl.h:59-70` (`p521_u64_subb`) — FND-276724
- `p521/src/scalar_impl.h:73-81` (`p521_sc_gte_n`) — FND-276724
- `p521/src/scalar_impl.h:90-102` (`p521_sc_csub_n`) — FND-276724
- `p521/src/scalar_impl.h:252-267` (`p521_scalar_add`) — FND-276724
- `p521/src/scalar_impl.h:510-521` (`p521_scalar_is_high`) — FND-276724
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-276724
- `p521/src/scalar_impl.h:31-56` — FND-278871
- `src/util.h:315-344` — FND-278871
- `p521/README.md:65-71` — FND-278871
- `src/int128_impl.h:8-16` — FND-278871
- `p521/src/scalar_impl.h:130-149` — FND-282117
- `p521/src/scalar_impl.h:104-126` — FND-282117
- `p521/src/scalar_impl.h:288-332` — FND-282117
- `p521/README.md:65-71` — FND-282117
- `src/assumptions.h:25-27` — FND-282117
- `src/util.h:315-344` — FND-282117
- `p521/src/scalar_impl.h:31-69` (`p521_u64_addc, p521_u64_subb`) — FND-139340
- `p521/src/scalar_impl.h:252-267` (`p521_scalar_add`) — FND-139340
- `p521/src/scalar_impl.h:568-587` (`p521_scalar_half`) — FND-139340
- `p521/src/eckey_impl.h:106-109` (`p521_eckey_privkey_tweak_add`) — FND-139340
- `p521/src/modules/schnorrsig/main_impl.h:65-70` (`secp521r1_schnorrsig_sign`) — FND-139340
- `p521/README.md:65-71` (`Security Highlights`) — FND-139340
- `p521/src/scalar_impl.h:59-81` (`p521_u64_subb / p521_sc_gte_n`) — FND-157627
- `p521/src/scalar_impl.h:176-332` (`p521_scalar_set_b66_wide / p521_scalar_set_b66 / p521_scalar_add / p521_scalar_mul`) — FND-157627
- `p521/src/modules/schnorrsig/main_impl.h:29-96` (`secp521r1_schnorrsig_sign`) — FND-157627
- `p521/src/modules/schnorrsig/main_impl.h:127-209` (`secp521r1_adaptor_presign`) — FND-157627
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`secp521r1_adaptor_adapt`) — FND-157627
- `p521/src/modules/hd/main_impl.h:139-209` (`secp521r1_hd_derive_priv`) — FND-157627
- `p521/src/ecmult_gen_impl.h:116-173` (`p521_ecmult_gen_blind`) — FND-157627
- `p521/src/scalar_impl.h:58-81` (`p521_u64_subb / p521_sc_gte_n`) — FND-158108
- `p521/src/scalar_impl.h:176-267` (`p521_scalar_set_b66_wide / p521_scalar_set_b66 / p521_scalar_add`) — FND-158108
- `p521/src/scalar_impl.h:510-521` (`p521_scalar_is_high`) — FND-158108

## Suggested fix for FND-223755

Rewrite the p521_u64_add3 fallback using explicit 32-bit limb values and bitwise carry masks that the compiler cannot turn into compare-and-branch carry propagation, and add an OpenRISC compile check to the constant-time suite.

## Suggested fix for FND-225074

Compute the borrow with masks instead of a comparison, for example from the top bit of a 32-bit difference, and check AVR builds for branches.

## Suggested fix for FND-276724

Compute the borrow from the sign bit of a 32-bit difference with masks instead of a compare-and-branch, and check 16-bit MSP430 builds for branches.

## Suggested fix for FND-278871

Avoid 64-bit intermediates in the fallback on 16-bit targets (explicit 16-bit-word carry propagation), or document that msp430-elf-gcc 9.3.1.11 builds are not constant-time, and add a disassembly check rejecting branches in this fallback.

## Suggested fix for FND-282117

Add branchless MSP430 carry helpers for the 64-bit additions in p521_mul64, p521_u64_add3 and line 139, and reject secret-dependent jumps in disassembly checks.

## Suggested fix for FND-139340

Replace native 128-bit carry/borrow extraction in `p521_u64_addc` and `p521_u64_subb` with pure 64-bit bitwise formulas (`((a & b) | ((a | b) & ~s)) >> 63` and `((~a & b) | (~(a ^ b) & d)) >> 63`), which emit zero conditional branches on `s390x` and `powerpc64`.

## Suggested fix for FND-157627

Compute the borrow bit with explicit bit-twiddling or a compiler barrier (such as a `volatile` mask or inline assembly `subcc`/`subxcc` sequence) so clang cannot emit conditional branches on SPARC V8.

## Suggested fix for FND-158108

Express the borrow propagation branchlessly with two `sltu` comparisons (`(a < b) | ((a - b) < bin)`) or a compiler barrier (or select the 32-bit half-word path), and verify branch-free lowering on RISC-V 64 in CI.
