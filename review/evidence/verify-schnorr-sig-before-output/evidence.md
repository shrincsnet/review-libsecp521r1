# Recorded evidence — Verify Schnorr signature in a temporary buffer before writing to output

Question: Should secp521r1_schnorrsig_sign self-verify the signature in a local buffer and only write and declassify sig132 after verification succeeds?

## FND-377711 — secp521r1_schnorrsig_sign writes and declassifies sig132 before self-verification

- Severity: **low** · Reviews: 3
- Full record: [FND-377711](https://shrincs.review/findings/FND-377711/)

In libsecp521r1 main_impl.h L68-82, secp521r1_schnorrsig_sign writes r_enc and s to sig132 and calls secp521r1_declassify on it before calling secp521r1_schnorrsig_verify, zeroing sig132 only afterward on failure—unlike Restricted.lean, which checks Verify first.

### What is happening

This finding is about `secp521r1_schnorrsig_sign` in `libsecp521r1` and its contrast with `Restricted.Sign`, not about SHRINCS itself. In `main_impl.h` lines 68 to 70, `secp521r1_schnorrsig_sign` copies the serialized nonce point `r_enc` and scalar `s` directly into the caller-supplied `sig132` buffer and calls `secp521r1_declassify` on `sig132` before calling `secp521r1_schnorrsig_verify` at line 77. It clears `sig132` only at line 81 if verification returns zero. Neither implementation persists auxiliary-randomness state.

### Why it matters

Under normal execution, a failed self-check zeroes `sig132` before returning zero. However, if execution stops or a shared output buffer is read between lines 68 and 81, the caller's buffer holds unverified signature bytes. Retrying with the same key, message, and auxiliary input deterministically recomputes the same nonce `k`, so comparing a faulted `s` left in `sig132` against a later valid signature would expose the secret scalar.
