# Recorded evidence — Document callback pointer lifetime and public-input precondition

Question: Should the headers state how long the pointer from label_lookup stays valid and that p521_scalar_inverse_var only accepts public inputs?

## FND-118094 — Silent Payments header omits the lifetime rule for the pointer that label_lookup returns

- Severity: **informational** · Reviews: 2
- Full record: [FND-118094](https://shrincs.review/findings/FND-118094/)

In libsecp521r1, check_label_batch clears its local label_ser after label_lookup returns, and scan_outputs reads the returned pointer only later. The port header states no lifetime rule for that pointer; the upstream secp256k1 header does.

### What is happening

This finding is about the libsecp521r1 port, not about the SHRINCS specification. In `p521/src/modules/silentpayments/main_impl.h`, `p521_sp_check_label_batch` passes its local `label_ser` to the callback at line 479 and keeps the returned pointer. At line 486 it clears `label_ser`, and it then returns. The scan reads it only later, at line 683. So the pointer must refer to storage outside `label_ser` that stays valid after the callback returns. The port's public header does not state this requirement, although the upstream header does.

### Why it matters

A callback author could return `label66` or a local buffer. In the first case the scan later reads 66 zero bytes, treats them as a zero tweak and fails. In the second case it reads storage that is no longer valid. The in-tree test callback returns cache storage, so the tests do not expose the gap.

## FND-174629 — The variable-time scalar inverse has no explicit public-input contract

- Severity: **informational** · Reviews: 3
- Full record: [FND-174629](https://shrincs.review/findings/FND-174629/)

The P-521 implementation uses p521_scalar_inverse_var in verification paths, but no source comment, taint assertion, or CI rule records that its input must be public.

### What is happening

This concerns the libsecp521r1 P-521 implementation, not SHRINCS itself. The source does not state that the variable-time inverse must receive only public scalars, and no checked rule rejects a new caller that passes a classified scalar.

### Why it matters

The current callers operate on signature values, but the boundary is convention-only. In `p521/src/ctime_tests.c`, lines 199-205, the secret key is undefined for signing and the produced signature is defined before verification. That test therefore cannot flag a future secret-input call to the variable-time inverse.
