# Recorded evidence — Add known-answer tests for long Schnorr messages and RFC 6979 nonce options

Question: Should the tests cover Schnorr challenges beyond the second SHAKE256 block, and RFC 6979 extra data, algorithm tags and retry draws?

## FND-164644 — No known-answer test drives p521_schnorr_challenge past the second SHAKE256 rate block

- Severity: **informational** · Reviews: 3
- Full record: [FND-164644](https://shrincs.review/findings/FND-164644/)

At libsecp521r1 5576d1da, every known-answer Schnorr, adaptor and MuSig2 test uses a 4, 7 or 32-byte message; none reaches the 50-byte threshold where p521_schnorr_challenge enters the third SHAKE256 block, leaving the framed absorb boundary untested against an expected digest or signature.

### What is happening

The fixed framing and key frames put the message at byte 223, so a 50-byte message reaches offset 272 and enters the third SHAKE256 block. Every pinned known-answer test uses a 4-, 7- or 32-byte message, so that boundary is never checked against an expected digest or signature.

### Why it matters

Yes for coverage. A regression in the absorb loop that dropped or duplicated the second permutation would keep all current known-answer tests passing while changing every challenge for messages of 50 bytes or more.

## FND-245064 — libsecp521r1 tests never exercise RFC 6979 extra data, algo16 domain tags, or retry draws

- Severity: **informational** · Reviews: 3
- Full record: [FND-245064](https://shrincs.review/findings/FND-245064/)

In rbitcoin-org/libsecp521r1, secp521r1_nonce_function_rfc6979 implements RFC 6979 section 3.6 optional data and algo16 suffixes and section 3.2.h.3 counter retries, but zero tests in p521/ call it directly or pass non-NULL data, non-NULL algo16, or counter > 0.

### What is happening

No P-521 test calls the exported nonce generator directly or passes non-null extra data, a non-null algorithm label, or a nonzero retry counter. All nine signing tests reaching it pass null callback and extra-data pointers, the internal helper passes a null algorithm label, and every test succeeds on the first draw. The public header also omits the 16-byte label, 32-byte extra-data, and retry-counter contracts on the callback typedef.

### Why it matters

The runtime code currently separates extra data and algorithm labels accurately. However, because those branches and the retry reseed sit at zero percent test execution, dropping or reordering them would pass every P-521 test target, and missing header length contracts risk caller buffer over-reads.
