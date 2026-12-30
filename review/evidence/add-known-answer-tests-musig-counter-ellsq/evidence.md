# Recorded evidence — Add fixed-byte tests for MuSig2 counter nonces and ElligatorSquared ECDH hashes

Question: Should the MuSig2 counter nonce and the two ElligatorSquared x-only ECDH hashes be checked against externally computed bytes?

## FND-125894 — No test compares secp521r1_musig_nonce_gen_counter output to fixed bytes

- Severity: **informational** · Reviews: 2
- Full record: [FND-125894](https://shrincs.review/findings/FND-125894/)

secp521r1_musig_nonce_gen_counter has four test calls. They require success, that counters 0 and 1 differ, that a null message of length 1 fails, and that an adaptor session verifies. None compares a pubnonce or partial signature to fixed bytes, and no Roasbeef vector file has a counter nonce.

### What is happening

This is about tests in libsecp521r1, not the SHRINCS scheme. Four calls exist. test_verify.c lines 438-443 require success and that counters 0 and 1 differ. Lines 446-458 require the adaptor session to verify. Line 1045 requires a null message of length 1 to fail. ctime_tests.c line 351 requires success. No call repeats its inputs, and none compares a pubnonce or partial signature to fixed bytes.

### Why it matters

Changing byte order, frame order, the tag, or null-extra framing still passes. Counter 0 is the same in either byte order, so counters 0 and 1 still differ, and both signers share one library, so the session still verifies. The other three modes in that file are compared to fixed Roasbeef bytes. Counter-mode signers can then disagree across versions while these tests still pass.

## FND-126047 — No test compares either ElligatorSquared x-only ECDH hash with an independent digest

- Severity: **informational** · Reviews: 2
- Full record: [FND-126047](https://shrincs.review/findings/FND-126047/)

secp521r1_ellsq.h specifies two 32-byte hashes for x-only ECDH. Tests only check that the two parties match, that a null hash pointer matches the framed function, and that a null prefix returns 0. No test compares those bytes with a fixed vector or an independent SHAKE256 digest.

### What is happening

This report is about libsecp521r1, not about the SHRINCS specification. No test compares either function's 32-byte output with a fixed vector or with an independent digest of x66 and the two encodings. p521/src/test_verify.c lines 638-645 and 672-676 only require the two parties to match, a null hashfp to match the bip324 result, and a null prefix to return 0. p521/src/ctime_tests.c lines 423, 433, and 517 check return codes. p521/fuzz/fuzz_p521.c never calls secp521r1_ellsq_xdh.

### Why it matters

Both parties run the same function, so equal outputs survive a wrong tag, a wrong frame order, or a wrong absorb order. The header presents these 32 bytes as the shared secret of BIP324-style x-only ECDH. Lines 53-64 have no test that fails when those bytes change. On the inputs tried here, the functions match an independent digest.
