# Recorded evidence — Add negative tests for adaptor signatures, adapt boundary secrets and failure clearing

Question: Should the adaptor tests reject (R, n-s) and a flipped R parity byte, cover adaptor secrets t >= n, and make failure clearing of sig132 observable?

## FND-297289 — No negative tests for (R, n-s) or R[0]^=0x80 on adaptor signatures

- Severity: **informational** · Reviews: 3
- Full record: [FND-297289](https://shrincs.review/findings/FND-297289/)

p521/src/test_verify.c has no negative assertion for (R, n-s) or R[0]^=0x80 on the adaptor even/odd completed signatures; both are accepted only positively at lines 256 and 271, and the file's sole negative Schnorr check flips s at lines 242-243.

### What is happening

This is about one implementation's test suite, not the scheme itself. In libsecp521r1's p521/src/test_verify.c, the adaptor even and odd blocks at lines 245-273 check only that the completed signature verifies at lines 256 and 271 and matches the stored vector. No test changes those signatures to (R, n-s) or flips bit 7 of R[0], and the file's only negative verification is a flipped low bit of s at lines 242-243.

### Why it matters

A verifier that accepts both s and n-s, or both parities of R, still passes every existing positive vector and the single s-bit test. A later change that re-admits these altered forms would therefore go unnoticed. The current code parses bit 7 as y parity and hashes all 132 signature bytes, so it rejects both forms today.

## FND-126695 — Record says adaptor adapt's boundary cases, t >= n included, are tested elsewhere; no test passes t >= n

- Severity: **informational** · Reviews: 3
- Full record: [FND-126695](https://shrincs.review/findings/FND-126695/)

A merged null-result record on the constant-time check of secp521r1_adaptor_adapt says its boundary cases, t >= n included, are covered separately in the ordinary tests. No pinned test calls adapt with an adaptor secret of n or more; the failing calls use an overflowing presig or t == 0.

### What is happening

This is about the libsecp521r1 library, not about SHRINCS itself. The pinned tests call adapt eight times. Six use valid inputs. The two failing calls (test_verify.c, lines 1066 and 1071) use an overflowing presignature scalar with a valid secret, and a zero secret. No call passes an adaptor secret of n or more: the test array holding n, n + 1, 2^521 and 2^528 - 1 (lines 792-799) is used for other key functions but never as the adapt secret. So t ≥ n is not tested.

### Why it matters

The library handles t ≥ n correctly by reading: the secret parser flags it and the output is cleared. But the record reports a gap as covered.

## FND-334532 — Adaptor completion's failure clearing of sig132 is tested only where the copied bytes are already zero

- Severity: **informational** · Reviews: 3
- Full record: [FND-334532](https://shrincs.review/findings/FND-334532/)

The only tests of the 132-byte failure clearing in secp521r1_adaptor_adapt pass a pre-signature whose first 66 bytes are zero, so those output bytes are zero from the copy at L266, not the clearing at L268. Clearing only the last 66 bytes passes every shipped test.

### What is happening

This is about libsecp521r1, not SHRINCS itself. The pre-signature those two calls pass is
zeroed in full at line 1053 and rewritten only from byte 66 onward, so the 66 bytes copied
at line 266 are zero in both calls. For those bytes the comparison is satisfied by the copy
rather than by the clearing, and clearing only the last 66 bytes passes every test the
project ships.

### Why it matters

The implementation is right: every failing call seen here cleared all 132 bytes. The
requirement is untested, so a change that stopped clearing the first 66 bytes would pass the
whole suite, the fuzzer and the constant-time run. The fuzzer never calls this function, and
these two are the only failing calls the suite makes.
