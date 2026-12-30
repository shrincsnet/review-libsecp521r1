# Recorded evidence — Build signatures in a local buffer before self-verification in Schnorr sign and adaptor presign

Question: Should secp521r1_schnorrsig_sign and secp521r1_adaptor_presign build the signature in a local buffer and copy it to the caller only after self-verification passes?

## FND-118577 — secp521r1_adaptor_presign overwrites aliased msg before preverify, causing false failure and zeroing msg

- Severity: **low** · Reviews: 3
- Full record: [FND-118577](https://shrincs.review/findings/FND-118577/)

In secp521r1_adaptor_presign (main_impl.h:181-193) and secp521r1_schnorrsig_sign (L68-82), the candidate 132-byte output is written directly to presig132/sig132 before self-verification re-reads msg. When output overlaps msg (not forbidden by the header), self-verify fails and zeros the buffer.

### What is happening

This finding is about the `libsecp521r1` library, not SHRINCS itself. In `p521/src/modules/schnorrsig/main_impl.h` (lines 181-193), `secp521r1_adaptor_presign` copies the 132-byte pre-signature into `presig132` before calling `secp521r1_adaptor_preverify` at line 188, which hashes `msg` again. When `presig132` overlaps `msg` (`msglen > 0`), writing `presig132` overwrites `msg` before verification runs, so verification computes a mismatched challenge, returns `0`, and line 192 zeroes all 132 bytes of `presig132`. The same sequence occurs in `secp521r1_schnorrsig_sign` (lines 68-82).

### Why it matters

Callers reusing a buffer in place get a deterministic false signing failure and have their original message bytes silently overwritten with zeroes.

## FND-154418 — secp521r1_schnorrsig_sign and adaptor_presign overwrite aliased msg or adaptor_point before self-verify

- Severity: **low** · Reviews: 2
- Full record: [FND-154418](https://shrincs.review/findings/FND-154418/)

Both signing functions write the 132-byte output buffer before running their self-verification call over msg (and adaptor_point in adaptor_presign). When the output aliases msg or adaptor_point, self-verify fails or aborts via illegal_callback before secret scrubbing and wipes caller input.

### What is happening

Both functions write the newly computed signature bytes directly into the caller's output pointer before invoking self-verification. When the output buffer overlaps the message buffer, that write overwrites the message before self-verification reads it, causing verification to fail and error cleanup to erase the caller's message. In adaptor pre-signing, when the 132-byte output buffer aliases the 132-byte adaptor public key, the overwritten key fails curve validation inside self-verification and triggers an immediate illegal-argument abort before stack-resident secret keys and nonces are cleared.

### Why it matters

Callers in constrained C environments often reuse a scratch buffer between message preparation and signing, and the public header does not warn against overlapping buffers. Beyond causing valid signing operations to fail and erase caller data, the adaptor pre-signing abort terminates the process with live secret key and nonce copies still present on the stack.
