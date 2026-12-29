# Recorded evidence — Check the packed-serializer result for the nonce point in schnorrsig_sign

Question: Should secp521r1_schnorrsig_sign check the return of p521_eckey_pubkey_serialize_packed, as adaptor presign already does, so that an infinite nonce point fails cleanly?

## FND-288849 — Schnorr signing ignores packed-serializer failure for an infinite nonce point

- Severity: **low** · Reviews: 3
- Full record: [FND-288849](https://shrincs.review/findings/FND-288849/)

At libsecp521r1 commit 5576d1da, secp521r1_schnorrsig_sign line 64 ignores p521_eckey_pubkey_serialize_packed for infinite R, unlike adaptor presign line 166. r_enc stays uninitialised; self-verify accepts iff those bytes encode k*G, so rejection is not guaranteed, though the result is valid.

### What is happening

This is about the libsecp521r1 implementation, not the scheme. If a fault makes R infinite, signing reads sixty-six uninitialised bytes of r_enc into the challenge and output instead of rejecting. Self-verification accepts exactly when those bytes equal the unique packed encoding of k*G, returning the ordinary valid signature; otherwise it rejects and zeroes the output. Rejection thus depends on stack contents, not the fault.

### Why it matters

Under the fault model of the comment at line 72, rejection depends on uninitialised stack contents, and signing is less defensive than presigning and verification. The accepting case releases only a valid signature, so no invalid signature or key disclosure follows; the defect is the unchecked failure and indeterminate read.
