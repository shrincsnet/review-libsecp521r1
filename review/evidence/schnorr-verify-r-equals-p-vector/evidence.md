# Recorded evidence — Add Schnorr verify vectors where the nonce point equals P or -P

Question: Should verify be tested with valid signatures whose nonce point R equals P or -P?

## FND-390058 — No pinned test verifies a valid Schnorr signature whose nonce point R equals P or -P

- Severity: **informational** · Reviews: 3
- Full record: [FND-390058](https://shrincs.review/findings/FND-390058/)

secp521r1_schnorrsig_verify accepts valid signatures with R = P (s = (1+e)*sk) or R = -P (s = (e-1)*sk), but no default-build test constructs that coincidence: the nine test_verify.c verify calls use signer nonces or fixed vectors whose R differs from P, and exhaustive builds use the fallback path.

### What is happening

Because v is non-zero modulo the prime order, the sum is infinity exactly when R + e*P = s*G. With R = P and s = (1+e)*sk the equation holds; with R = -P and s = (e-1)*sk it also holds, so both are accepted. No pinned default-build test constructs either: every secp521r1_schnorrsig_verify call in test_verify.c checks a signer-produced signature or a fixed vector whose nonce point is not P. The exhaustive-order verifications could hit R = P by chance in the tiny groups, but they take the fallback branch, not the Antipa code that production uses.

### Why it matters

The verifier is correct at the pinned commit. A change that rejected this coincidence, or a broken equal-point branch in the Antipa additions, would pass every pinned test.
