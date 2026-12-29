# Recorded evidence — Add missing VERIFY and checkmem guards to scalar helpers

Question: Should the 9x64 scalar helpers (signed conversions and cmov) have the same VERIFY and CHECKMEM checks as their field and low-order siblings?

## FND-180310 — Scalar conditional move omits checkmem destination guard

- Severity: **informational** · Reviews: 4
- Full record: [FND-180310](https://shrincs.review/findings/FND-180310/)

p521_scalar_cmov (scalar_impl.h L555-566) omits SECP256K1_CHECKMEM_CHECK_VERIFY and P521_SCALAR_VERIFY(r), present in field_9x58 L339-349, field_21x25 L262-272 and scalar_low L198-208. Under VERIFY plus Valgrind/MSan an uninitialized scalar destination is unreported where field path reports it.

### What is happening

This finding is about rbitcoin-org/libsecp521r1, not SHRINCS. Under a build combining VERIFY with Valgrind or MemorySanitizer, a destination scalar whose memory is not initialized is masked away when flag is 1 because mask0 is zero, so the read is invisible; the field conditional move reports the corresponding destination through its definedness check. The production scalar conditional move has no equivalent detector, and no comment states that the difference is intentional.

### Why it matters

All existing scalar call sites write the destination before calling the operation, so no live runtime failure is shown. The missing detector leaves a coverage hole for future callers and makes the scalar and field checks inconsistent; actionable as an informational diagnostic defect.

## FND-220168 — Scalar signed62/signed30 helpers omit the range checks their siblings make

- Severity: **low** · Reviews: 4
- Full record: [FND-220168](https://shrincs.review/findings/FND-220168/)

The four p521 scalar signed62/signed30 conversion helpers in p521/src/scalar_impl.h contain no P521_SCALAR_VERIFY calls, while sibling scalar helpers assert inputs and outputs are below n; every current caller does assert before and after.

### What is happening

This concerns one implementation, not the scheme. In scalar_impl.h, the four signed62 and signed30 conversion helpers contain no P521_SCALAR_VERIFY call on their p521_scalar input or output: the to_signed helpers omit the entry check and the from_signed helpers omit the exit check that siblings make. Current inverse callers verify before and after, so the bound holds only through callers.

### Why it matters

A direct caller bypassing the inverse wrappers can pass a scalar at or above n into a converter or decode signed limbs into an out-of-range scalar without a VERIFY-build diagnostic. Under VERIFY, direct calls with n to all four returned without aborting while sibling helpers aborted on the same value. No tree path does this today and non-VERIFY builds omit the check, so no consensus consequence follows.
