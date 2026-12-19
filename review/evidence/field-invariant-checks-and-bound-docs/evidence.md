# Recorded evidence — Tighten field storage verification and correct normalization and modinv bound comments

Question: Should p521_fe_from_storage verify that bits above bit 520 are clear before masking, and should the normalize and modinv64 bound comments state the true limits?

## FND-115955 — p521_fe_from_storage silently truncates storage values above p

- Severity: **low** · Reviews: 2
- Full record: [FND-115955](https://shrincs.review/findings/FND-115955/)

In libsecp521r1, p521_fe_from_storage masks away bits at or above 2^521 in both 9x58 and 21x25 backends before P521_FE_VERIFY runs. Only exact p is rejected; values >= p+1 silently truncate mod 2^521 into different canonical field elements instead of failing verification.

### What is happening

Both field backends mask away bits at or above bit 521 while unpacking storage constants, before the verification check ever runs. Because the verification routine only checks limb bounds and rejects the exact all-ones encoding of the prime modulus, any storage value greater than the prime has its upper bits silently discarded modulo 2^521. As a result, malformed constants like p+1, p+2, or 2p silently become 0, 1, or p-1 and pass verification without error.

### Why it matters

If a precomputed table entry or serialized storage constant is ever corrupted with excess high bits, the library silently computes with the wrong field element instead of catching the bug during testing or verification.

## FND-115609 — normalize pass-1 t8 can exceed TOPM; true maximum is TOPM+63

- Severity: **informational** · Reviews: 3
- Full record: [FND-115609](https://shrincs.review/findings/FND-115609/)

In p521/src/field_9x58_impl.h:49-61, pass-1 normalization does not bound final t8 by TOPM. Legal magnitude-m inputs with n[0..7]=2m*M and n[8]=TOPM yield t8=TOPM+(2m-1) (TOPM+63 at m=32), still passing L61 (t8>>58)==0 but refuting the prior tight-bound claim.

### What is happening

That bound only holds when every limb starts at its maximum allowed value, because masking the top limb reduces it enough to cancel the incoming carry. A valid input can instead set the eight lower limbs to their maximum magnitude bound while setting the top limb equal to the mask itself. In that case, no bits are folded out of the top limb, and the carry chain from the lower limbs adds twice the magnitude minus one, pushing the top limb up to sixty-three above the mask at magnitude thirty-two.

### Why it matters

The code itself remains safe because the top limb still stays well below the fifty-eight-bit assertion limit and the second pass finishes normalization. However, the recorded mathematical bound is false and overstated the tightness of the intermediate invariant.

## FND-115718 — p521_modinv64_normalize_62 requires modulus m >= 2^496, not any odd m >= 1

- Severity: **informational** · Reviews: 2
- Full record: [FND-115718](https://shrincs.review/findings/FND-115718/)

p521_modinv64_normalize_62 checks only t[8] >> 63 before its first conditional add, so r <= -m forces t[8] < 0 over (-2^62, 2^62) limbs iff m >= 2^496. GRV-077001's claim of no minimum modulus (smallest odd m=1) is false, though deployed P and N exceed 2^496.

### What is happening

The routine checks only the top limb's sign bit before its first conditional addition. Because the eight lower limbs can be negative up to a combined magnitude of two to the 496 minus one, a negative input at or below minus the modulus is guaranteed to make the top limb negative only when the modulus is at least two to the 496. For smaller moduli, such as three with input minus five, the first addition is skipped and the final result stays negative.

### Why it matters

This does not affect the curve's deployed field prime or group order, because both exceed two to the 496. However, reusing the routine with smaller odd moduli would silently produce out-of-range outputs.
