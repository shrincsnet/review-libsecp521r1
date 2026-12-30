# Recorded evidence — Add missing adaptor, MuSig2 adaptor and aux_rand tests

Question: Should test_verify.c cover adaptor rejection paths, odd effective nonces and varied aux_rand32 bytes?

## FND-323948 — P-521 MuSig2 adaptor test never reaches odd effective nonce

- Severity: **informational** · Reviews: 2
- Full record: [FND-323948](https://shrincs.review/findings/FND-323948/)

The only P-521 MuSig2 test in the cited files that passes an adaptor point uses inputs whose aggregate nonce and effective nonce both have even y. A port retaining BIP 340 parity negation on this path passes it but fails pre-verification and extraction for adaptor secret 3.

### What is happening

This is about the P-521 MuSig2 tests, not SHRINCS itself. The effective nonce and the aggregate nonce before T both have even y. Other MuSig2 tests pass no adaptor; Schnorr adaptor tests use other signing functions. No test reaches a MuSig2 session with odd effective nonce or parity changed by T. A port that keeps the BIP 340 negation only for odd effective nonce here could pass every test, since it does nothing for even y, yet miscomputes partial signatures or extraction elsewhere.

### Why it matters

A BIP 340 MuSig2-adaptor port can retain the removed parity negation, and the tests will not show it. For odd effective nonce, pre-verification fails and extraction returns n - 3 instead of 3; adaptor secret 3 makes both go wrong.

## FND-172237 — No shipped test covers secp521r1_adaptor_extract NULL adaptor_point, input rejection, or failure zeroing

- Severity: **informational** · Reviews: 3
- Full record: [FND-172237](https://shrincs.review/findings/FND-172237/)

At libsecp521r1 5576d1da, secp521r1_adaptor_extract has six test calls (test_verify.c:257,272,457; tests_exhaustive_order_impl.h:361; ctime_tests.c:256,262), zero in tests.c/fuzz_p521.c. None covers adaptor_point == NULL, mismatched R, s/z >= n, s == z, invalid adaptor_point, or failure zeroing.

### What is happening

This finding concerns the external P-521 library `libsecp521r1`, not SHRINCS. Across all pinned test and fuzz files, `secp521r1_adaptor_extract` has six call sites (`test_verify.c:257, 272, 457`; `tests_exhaustive_order_impl.h:361`; `ctime_tests.c:256, 262`), and zero in `tests.c`, the full-order `#else` branch of `tests_exhaustive.c`, or `fuzz_p521.c`. None tests `adaptor_point == NULL`, mismatched `R`, `s >= n`, `z >= n`, `s == z`, invalid `adaptor_point`, or `NULL` required pointers. `test_verify.c` has zero negative calls (despite testing `adaptor_adapt` failures at lines 1051–1074), and the sole failing call (`ctime_tests.c:262`) checks only `ret == 0` without checking that `extracted` was zeroed.

### Why it matters

Disjoint inputs pass the pinned checks today, so there is no new runtime break. However, regressions in the `adaptor_point == NULL` mode, rejection checks, or failure zeroing would pass every shipped test undetected.

## FND-174445 — No shipped test asserts rejection in secp521r1_adaptor_preverify, leaving forged and R == T inputs unguarded

- Severity: **informational** · Reviews: 3
- Full record: [FND-174445](https://shrincs.review/findings/FND-174445/)

At libsecp521r1 5576d1da, secp521r1_adaptor_preverify has four unit-test calls (test_verify.c:253,268,454; tests_exhaustive_order_impl.h:358) and one fuzz call (fuzz_p521.c:129). None asserts == 0, leaving all six reachable rejection paths untested.

### What is happening

This finding concerns the external P-521 library `libsecp521r1`, not SHRINCS. Across all shipped C test suites and the Python reference script, no test asserts that `secp521r1_adaptor_preverify` returns `0`. Its four unit-test calls (`test_verify.c:253, 268, 454`; `tests_exhaustive_order_impl.h:358`) all assert `== 1`; `tests.c`, `tests_exhaustive.c`, and `ctime_tests.c` have zero direct calls; `fuzz_p521.c:129–130` checks only `0 || 1`; and `reference.py:481` checks only positive vectors. None of its six reachable rejection paths or `secp521r1_context_static` compatibility is tested.

### Why it matters

The pinned code currently runs all six checks, so there is no immediate runtime forgery break. However, replacing lines 224–248 with `return 1;` leaves every shipped test suite and fuzz assertion passing, allowing regressions in `R == T`, canonical encoding, or equation verification to go undetected.

## FND-165093 — Pinned signature vectors never vary Schnorr aux_rand32 bytes 0 to 30

- Severity: **informational** · Reviews: 4
- Full record: [FND-165093](https://shrincs.review/findings/FND-165093/)

At 5576d1da every pinned known-answer comparison for schnorrsig_sign and adaptor_presign uses aux_rand32 = 0^31 || 0x04. Full-pattern tests check only return or verify, so zeroing aux bytes 0..30 before the mask hash would pass every pinned comparison.

### What is happening

This is about libsecp521r1, not SHRINCS. Every pinned known-answer comparison of a signature or presignature passes `aux_rand32` as 31 zero bytes followed by `0x04`. Other pinned tests pass a full non-zero pattern, but they verify the signature or check timing instead of comparing output bytes.

### Why it matters

This is a test-coverage gap, not a current implementation defect. Because aux is the caller-supplied randomness mixed into the deterministic nonce, a port that hashed only the last aux byte (or zeroed bytes 0 to 30 first) would still reproduce every shipped signature vector and pass every pinned byte comparison.
