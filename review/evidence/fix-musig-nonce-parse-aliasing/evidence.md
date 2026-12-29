# Recorded evidence — Parse MuSig nonces before clearing the output buffer

Question: Should secp521r1_musig_pubnonce_parse and secp521r1_musig_aggnonce_parse still work correctly when the input buffer aliases the output nonce data?

## FND-160409 — musig_pubnonce_parse clears aliased in132 to (0, sqrt(b)) and returns 1 with a different nonce

- Severity: **low** · Reviews: 3
- Full record: [FND-160409](https://shrincs.review/findings/FND-160409/)

secp521r1_musig_pubnonce_parse memsets its 268-byte nonce before parsing in132. With in132 = nonce->data in one allocation, the clear zeroes the input; both 66-byte halves decode to valid point (0, sqrt(b)) and the call returns 1 with a nonce of two P0 points instead of the caller's points.

### What is happening

This finding is about libsecp521r1, not SHRINCS. In `p521/src/modules/musig/session_impl.h`, L232 clears the 268-byte `nonce` with `memset` before L236 parses the 132-byte `in132`. If `in132` points into `nonce` (for example `in132 == nonce->data`), the clear zeroes the input. Both 66-byte halves then decode as `0x00^66`, which is accepted as the valid curve point `(0, sqrt(b))`; the call saves a nonce of two such points into `nonce` and returns 1.

### Why it matters

Ordinary disjoint calls are correct. The overlap requires a caller-chosen shared buffer, which the header neither documents nor forbids. The call reports success with a valid but unintended public nonce after destroying the input bytes, the same fail-open class accepted at low severity for `hd_xpub_parse` and `hd_xpriv_parse`. No secret is disclosed.

## FND-178421 — musig_aggnonce_parse clears aliased in132 to (0, sqrt(b)) and returns 1 with another aggregate nonce

- Severity: **low** · Reviews: 4
- Full record: [FND-178421](https://shrincs.review/findings/FND-178421/)

secp521r1_musig_aggnonce_parse memsets its 268-byte nonce before parsing in132. With in132 = nonce->data, the clear zeroes the input; both 66-byte halves decode to valid point (0, sqrt(b)) and the call returns 1 with an aggregate nonce of two P0 points instead of the caller's U and V.

### What is happening

This finding is about libsecp521r1, not SHRINCS. In `p521/src/modules/musig/session_impl.h`, line 266 clears the 268-byte `nonce` with `memset` before line 270 parses `in132`. If `in132` points into `nonce` (for example `in132 == nonce->data`), the clear zeroes the input. Both 66-byte halves then decode as `0x00^66`, which is accepted as the valid curve point `(0, sqrt(b))`; the call saves an aggregate nonce of two such points into `nonce` and returns 1.

### Why it matters

Ordinary disjoint calls are correct. The overlap requires a caller-chosen shared buffer, which the header neither documents nor forbids. The call reports success with a valid but unintended aggregate nonce after destroying the input bytes, the same fail-open class accepted at low severity for `hd_xpub_parse` and `ecdsa_recover`.
