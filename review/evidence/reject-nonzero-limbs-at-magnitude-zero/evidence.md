# Recorded evidence — Reject nonzero limbs on magnitude-0 elements in the field verifier

Question: Should the field verifier require all limbs to be zero when magnitude is 0, so uint64_t/uint32_t wraparound in add, sub and sub2 cannot pass VERIFY?

## FND-121131 — p521_fe_impl_sub_unchecked wraps uint64_t at m=31 on normalized mag-0 input, passing VERIFY

- Severity: **informational** · Reviews: 3
- Full record: [FND-121131](https://shrincs.review/findings/FND-121131/)

GRV-073748 claims p521_fe_impl_sub_unchecked cannot overflow uint64_t for m_a+m <= 31. However, P521_FE_VERIFY admits normalized=1, magnitude=0 elements with nonzero limbs up to 2^58-1; at m=31, a.n[0]=64 wraps uint64_t to 0, passing output P521_FE_VERIFY while corrupting the value by -2^64 mod p.

### What is happening

This finding is about `libsecp521r1`'s field verifier and that review note's overflow-freedom proof. Because `p521_fe_impl_verify` substitutes `m = 1` whenever `a->normalized == 1`, it accepts `normalized == 1`, `magnitude == 0` with nonzero limbs up to `2^58 - 1`. At `m = 31` (`0 + 31 + 1 <= 32`), `c = 2^64 - 64`, so any `a->n[0] >= 64` overflows `uint64_t` modulo `2^64`. For `a->n[0] = 64` and `b = 0`, `r->n[0]` wraps to `0`, passing output verification while silently corrupting the value by `-2^64 mod (2^521 - 1)`.

### Why it matters

Current callers pass `m <= 8` and never create nonzero magnitude-0 elements, so runtime calls are unaffected, but the verifier fails to block silent modular corruption at `m = 31` and the prior proof is false.

## FND-122443 — Field verifier admits nonzero magnitude-0 limbs, allowing uint64_t wrap

- Severity: **low** · Reviews: 2
- Full record: [FND-122443](https://shrincs.review/findings/FND-122443/)

P521_FE_VERIFY admits normalized=1, magnitude=0 elements with nonzero limbs (field_impl.h:72-75, field_9x58_impl.h:19-26). Adding magnitude-32 (64M) and magnitude-0 (64) wraps uint64_t to 0 while passing verification, refuting the universal no-overflow claim.

### What is happening

The verifier allows a field element to be marked normalized with magnitude zero while still holding nonzero limbs, because it only checks that magnitude is at most one and the backend uses a limb multiplier of one for normalized values. Since addition permits a magnitude-32 value plus a magnitude-0 value, adding a maximal magnitude-32 limb to a normalized magnitude-0 limb of 64 equals 2^64, which wraps to zero in 64-bit arithmetic while both inputs and the corrupted output pass verification.

### Why it matters

This refutes the universal no-overflow safety claim for verifier-admitted values. Although the separate check on the eighteen header constants still holds, debug verification fails to catch a silent 64-bit wraparound that alters the field value.

## FND-122847 — p521_fe_sub 9x58 wraps uint64_t at normalized magnitude 0 with m=31

- Severity: **low** · Reviews: 3
- Full record: [FND-122847](https://shrincs.review/findings/FND-122847/)

On libsecp521r1's 9x58 backend, p521_fe_verify admits normalized=1, magnitude=0 elements with limbs up to M=2^58-1. Calling p521_fe_sub with m=31 wraps uint64_t (a->n[0]+64*M >= 2^64) while passing P521_FE_VERIFY, silently altering the field value by -2^64 mod p.

### What is happening

The field verifier allows a normalized element to have magnitude zero while still holding nonzero limbs up to the single-limb maximum, because normalized elements use a verifier multiplier of one rather than twice the magnitude. When subtracting a zero element with magnitude bound thirty-one on the nine-limb backend, the wrapper accepts the call and adds sixty-four times the limb maximum. Adding sixty-four to the first limb wraps sixty-four-bit unsigned arithmetic to zero, passing output verification while silently corrupting the field value.

### Why it matters

Silent wraparound produces an incorrect field element off by two to the sixty-four modulo the prime while passing all debug verification checks. Although current tests only use magnitude-one inputs, any caller constructing normalized magnitude-zero elements can trigger silent corruption.

## FND-144760 — 9x58 fe_add wraps uint64_t on verifier-admitted normalized mag-0 limbs

- Severity: **informational** · Reviews: 3
- Full record: [FND-144760](https://shrincs.review/findings/FND-144760/)

Confirms MIS-002903 overturning GRV-086147: while negate m<=31 and 21x25 uint32_t stay wrap-free, P521_FE_VERIFY admits normalized=1 magnitude=0 nonzero limbs, so p521_fe_add(get_bounds(32), a) wraps 9x58 uint64_t to 0 silently with -2^64 mod p error while passing exit VERIFY.

### What is happening

Negation (`m <= 31`) stays wrap-free on both backends and `21x25` `uint32_t` limbs never wrap (`65 * (2^25 - 1) < 2^32`), but the universal `p521_fe_add` claim fails on inputs admitted by `P521_FE_VERIFY`. `p521/src/field_impl.h:72-76` checks only `magnitude <= 1` when `normalized == 1`, and `p521/src/field_9x58_impl.h:19-32` uses multiplier `m = a->normalized ? 1 : 2 * a->magnitude` (line 21), admitting `normalized == 1, magnitude == 0` with nonzero limbs up to `P521_FE_M = 2^58 - 1`. Adding `r = p521_fe_get_bounds(32)` (`n[0..7] = 64 * M = 2^64 - 64`, `magnitude = 32`) and `a` (`normalized = 1, magnitude = 0, n[0] = 64`) passes entry verification and `32 + 0 <= 32` (`field_impl.h:246-248`), then wraps `uint64_t` `r.n[0]` to `0` (`field_9x58_impl.h:324-328`), passing exit verification (`field_impl.h:252`) while shifting the residue by `-2^64 mod (2^521 - 1)`.

### Why it matters

Yes. The universal "every valid sum stays `<= 2^64 - 64 < 2^64`" statement is false under the codebase's own `P521_FE_VERIFY` contract, which lets a magnitude-`32 + 0` addition wrap `uint64_t` silently on `9x58` and corrupt the field value.

## FND-117542 — Null result wrongly says m=0 sub and sub2 see only zero b

- Severity: **informational** · Reviews: 3
- Full record: [FND-117542](https://shrincs.review/findings/FND-117542/)

The merged null result says at m=0 b must be zero so sub and sub2 coincide. P521_FE_VERIFY admits normalized magnitude-0 elements with nonzero limbs; at m=0 the routines differ for b=(1,0,...), and a=(1,0,...) with b=0 fails output VERIFY on both layouts.

### What is happening

This finding is about rbitcoin-org/libsecp521r1, not SHRINCS itself. A merged null result says that at m=0 the two subtraction routines coincide because b must be zero. That is false: a normalized magnitude-0 element may have nonzero limbs and still pass P521_FE_VERIFY. With a zero and b one at m=0, sub returns low limb 2M-1 and sub2 returns 2M-2. With a one and b zero, both return 2M+1 while the wrapper records magnitude 1, exceeding the output limb bound 2M.

### Why it matters

Yes, as an informational record correction with a low-severity internal invariant consequence. The record's legal-corner no-defect claim is false on both limb layouts, although no current producer writes nonzero limbs into a normalized magnitude-0 element and callers use m at least 1. The main residue and p-multiple formulas remain correct.
