# Reproduction — Compute scalar zero/one/equality tests and sign returns without branches

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:486-566` (`p521_scalar_is_zero, p521_scalar_is_even, p521_scalar_negate, p521_scalar_cond_negate, p521_scalar_e`) — FND-174320
- `p521/README.md:62-71` — FND-174320
- `p521/src/scalar_impl.h:523-535` (`p521_scalar_negate`) — FND-289979
- `p521/src/scalar_impl.h:486-494` (`p521_scalar_is_zero`) — FND-289979
- `p521/src/scalar_impl.h:58-70` (`p521_u64_subb`) — FND-289979
- `p521/src/scalar.h:17-20` (`p521_scalar type (9 x uint64_t)`) — FND-289979
- `src/util.h:315-318` (`USE_FORCE_WIDEMUL_INT128_STRUCT selection`) — FND-289979
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-289979
- `p521/src/p521_impl.h:630-642` (`secp521r1_ec_seckey_negate`) — FND-289979
- `p521/src/ecmult_gen_impl.h:160-165` (`p521_ecmult_gen_blind scalar update`) — FND-289979
- `p521/src/modules/schnorrsig/main_impl.h:305-309` (`adaptor signature scalar negate`) — FND-289979
- `p521/src/curves/secp521r1.h:61-62` (`P521_SC_WORDS 9 and P521_SC_N`) — FND-289979
- `p521/src/scalar_impl.h:537-544` (`p521_scalar_cond_negate`) — FND-290134
- `p521/src/scalar_impl.h:486-494` (`p521_scalar_is_zero`) — FND-290134
- `p521/src/scalar_impl.h:523-535` (`p521_scalar_negate`) — FND-290134
- `p521/src/scalar_impl.h:555-566` (`p521_scalar_cmov`) — FND-290134
- `p521/src/scalar_impl.h:58-70` (`p521_u64_subb`) — FND-290134
- `p521/src/scalar_impl.h:151-153` (`p521_scalar_clear`) — FND-290134
- `p521/src/scalar.h:17-20` (`p521_scalar type (9 x uint64_t)`) — FND-290134
- `src/util.h:315-318` (`USE_FORCE_WIDEMUL_INT128_STRUCT selection`) — FND-290134
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-290134
- `p521/src/curves/secp521r1.h:61-62` (`P521_SC_WORDS 9 and P521_SC_N`) — FND-290134
- `p521/src/scalar_impl.h:496-503` (`p521_scalar_is_one`) — FND-290867
- `p521/src/scalar.h:43` (`p521_scalar_is_one declaration`) — FND-290867
- `p521/src/tests.c:286-313` (`p521_scalar_is_one test calls`) — FND-290867
- `p521/src/tests_exhaustive_order_impl.h:81-102` (`p521_scalar_is_one exhaustive checks`) — FND-290867
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-290867
- `p521/src/scalar_impl.h:546-552` (`p521_scalar_eq`) — FND-291312
- `p521/src/scalar.h:47` (`p521_scalar_eq declaration`) — FND-291312
- `p521/src/tests.c:265-270` (`p521_scalar_eq test call`) — FND-291312
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-291312
- `p521/src/scalar_impl.h:496-503` (`p521_scalar_is_one`) — FND-294359
- `p521/src/scalar_impl.h:486-494` (`p521_scalar_is_zero (acc32 fold contrast)`) — FND-294359
- `p521/src/scalar.h:42-45` (`p521_scalar_is_zero / is_one declarations`) — FND-294359
- `p521/src/scalar.h:17-23` (`p521_scalar 9 x uint64_t and p521_scalar_one`) — FND-294359
- `p521/src/tests.c:286-313` (`p521_scalar_is_one call sites L291, L311, L313`) — FND-294359
- `p521/src/ctime_tests.c:92-114` (`constant-time scalar arithmetic list; is_one not called`) — FND-294359
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-294359
- `p521/src/scalar_impl.h:209-224` (`p521_scalar_set_b66`) — FND-294350
- `p521/src/scalar_impl.h:73-81` (`p521_sc_gte_n`) — FND-294350
- `p521/src/scalar_impl.h:226-233` (`p521_scalar_set_b66_seckey`) — FND-294350
- `p521/src/scalar.h:30-32` (`p521_scalar_set_b66, p521_scalar_set_b66_wide, p521_scalar_set_b66_seckey declarations`) — FND-294350
- `p521/src/scalar_impl.h:176-224` (`p521_scalar_set_b66_wide and p521_scalar_set_b66`) — FND-294350
- `p521/src/p521_impl.h:590-605` (`secp521r1_ec_seckey_verify and secp521r1_ec_pubkey_create_helper call p521_scalar_set_b66_seckey at `) — FND-294350
- `p521/src/modules/hd/main_impl.h:85-93` (`p521_hd_validate_xpriv returns p521_scalar_set_b66_seckey at L92`) — FND-294350
- `p521/src/modules/silentpayments/main_impl.h:580-592` (`seckey parsing of input hash and scan key`) — FND-294350
- `src/util.h:341-344` (`SECP256K1_WIDEMUL_INT64 fallback`) — FND-294350
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-294350
- `p521/src/scalar_impl.h:537-544` — FND-280750
- `p521/src/scalar_impl.h:523-535` — FND-280750
- `p521/src/scalar_impl.h:555-566` — FND-280750
- `p521/src/scalar_impl.h:63-69` — FND-280750
- `p521/src/ctime_tests.c:92-105` — FND-280750
- `p521/README.md:65-71` — FND-280750
- `src/assumptions.h:25-27` — FND-280750
- `p521/src/scalar_impl.h:537-544` (`p521_scalar_cond_negate`) — FND-289397
- `p521/src/scalar_impl.h:555-566` (`p521_scalar_cmov`) — FND-289397
- `p521/src/scalar_impl.h:523-535` (`p521_scalar_negate`) — FND-289397
- `p521/src/scalar.h:17-20` (`p521_scalar type (9 x uint64_t)`) — FND-289397
- `src/util.h:315-318` (`USE_FORCE_WIDEMUL_INT128_STRUCT selection`) — FND-289397
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-289397
- `p521/src/scalar_impl.h:58-70` (`p521_u64_subb`) — FND-289397
- `p521/src/scalar_impl.h:486-494` (`p521_scalar_is_zero`) — FND-289397
- `p521/src/curves/secp521r1.h:61` (`P521_SC_WORDS 9`) — FND-289397

## Suggested fix for FND-174320

Replace the unbarriered `== 0` predicates and `2 * (flag == 0) - 1` return expression with branchless bitwise arithmetic behind a compiler optimization barrier (for example, `1 - 2 * vflag` using `volatile int vflag = flag`).

## Suggested fix for FND-289979

Rewrite the `acc32 == 0` return as a mask (for example accumulate a compare result without a branch or use an arithmetic shift to build the mask) so avr-gcc 7.3.0 does not emit `brne`; alternatively use a newer avr-gcc or a target with a conditional-move/test-instruction sequence.

## Suggested fix for FND-290134

Rewrite the `acc32 == 0` return and the `2 * (flag == 0) - 1` return as branchless masks so avr-gcc 7.3.0 emits no `brne`; a newer avr-gcc avoids the zero-test branch.

## Suggested fix for FND-290867

Avoid the libgcc 64-bit equality call on AVR (compare the folded 32-bit halves with a mask or the `acc32` fold) so avr-gcc 7.3.0 does not emit `call __cmpdi2_s8` followed by `breq`.

## Suggested fix for FND-291312

Avoid the libgcc 64-bit equality call on AVR (compare the folded 32-bit halves with a mask) so avr-gcc 7.3.0 does not emit `call __cmpdi2_s8` followed by `breq`.

## Suggested fix for FND-294359

Build with -mcmov, or replace the equality test with a branchless mask/compare.

## Suggested fix for FND-294350

Build with -mcmov, or compute line 218 with a mask instead of (int)(hi != 0).

## Suggested fix for FND-280750

Compute the return value without a comparison branch (for example from explicit mask arithmetic), and add a disassembly check rejecting a conditional jump at line 543 on 16-bit targets.

## Suggested fix for FND-289397

Compile for OpenRISC with `-mcmov` and rewrite the returned sign and the 32-bit-half subtract with masks, or use the 21x25 backend.
