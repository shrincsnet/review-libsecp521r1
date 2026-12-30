# Recorded evidence — Add negative-input and output-zeroing tests for HD seckey and serialization APIs

Question: Should the HD key-extraction and serialization functions have tests for malformed inputs and for zeroing of the output on failure?

## FND-120340 — No test exercises secp521r1_hd_xpub_pubkey on malformed, all-zero, or NULL inputs or checks zeroing

- Severity: **informational** · Reviews: 2
- Full record: [FND-120340](https://shrincs.review/findings/FND-120340/)

In rbitcoin-org/libsecp521r1, secp521r1_hd_xpub_pubkey is called only twice in the entire test suite (test_verify.c:190 and 203), both on valid xpubs returning 1. No test exercises malformed xpubs (all-zero, x = p, non-curve x, nonzero spare bits), NULL arguments, or output zeroing on failure.

### What is happening

This finding is about a test-coverage gap in `rbitcoin-org/libsecp521r1`. Across the entire repository, `secp521r1_hd_xpub_pubkey` is called only twice in tests (`p521/src/test_verify.c` lines 190 and 203), both times on valid extended public keys expecting return `1`. No test calls `secp521r1_hd_xpub_pubkey` with an all-zero `xpub`, `x = 2^521 - 1`, a non-curve `x`-coordinate, nonzero reserved bits in byte 80, a wrong header, or `NULL` arguments, and no test asserts that `pubkey` is zeroed after failure.

### Why it matters

Yes for regression testing of a public key-extraction API. Although `p521_hd_validate_xpub` currently rejects malformed extended public keys and line 279 zeroes `pubkey`, the entire failure path (`lines 281-283`) and `ARG_CHECK` behavior of `secp521r1_hd_xpub_pubkey` are dead code in tests, so removing validation or failure zeroing would pass the entire test suite.

## FND-120691 — No test passes a zero-initialized or malformed xpriv to secp521r1_hd_xpriv_serialize

- Severity: **informational** · Reviews: 4
- Full record: [FND-120691](https://shrincs.review/findings/FND-120691/)

In rbitcoin-org/libsecp521r1, secp521r1_hd_xpriv_serialize round-trip is tested on valid keys (test_verify.c:177-180, fuzz_p521.c:159-161), but zero tests pass an all-zero or malformed xpriv, leaving its entire failure and output-zeroing branch (main_impl.h:296-300) unexecuted.

### What is happening

This finding is about a test-coverage gap in `rbitcoin-org/libsecp521r1`. Although valid serialize-then-parse round-trips are tested (`p521/src/test_verify.c` lines 177-180 and `p521/fuzz/fuzz_p521.c` lines 159-161), no test anywhere in the repository ever passes a zero-initialized or malformed `secp521r1_hd_xpriv` to `secp521r1_hd_xpriv_serialize`. Every call in the test suite and fuzzer supplies a valid key expecting return `1`, leaving the entire failure and output-zeroing branch (lines 296-300) unexecuted.

### Why it matters

Yes for regression coverage of extended private-key serialization. While `p521_hd_validate_xpriv` currently rejects zeroed or invalid keys and line 297 zeroes `out146`, a regression skipping validation or leaving stale private-key bytes in `out146` on failure would pass every test and fuzzer check.

## FND-122409 — secp521r1_hd_xpriv_seckey has zero negative, out-of-range, or NULL-pointer unit tests

- Severity: **informational** · Reviews: 3
- Full record: [FND-122409](https://shrincs.review/findings/FND-122409/)

In rbitcoin-org/libsecp521r1, secp521r1_hd_xpriv_seckey (hd/main_impl.h:257-273) is called only once across all tests (test_verify.c:181, valid master xpriv). Zero tests cover d = 0, d >= n, non-zero high bits in data[80], NULL seckey66/xpriv, or output zeroing on failure.

### What is happening

This is about the `libsecp521r1` HD unit test suite, not the SHRINCS scheme itself. Across all test files and the fuzz harness, `secp521r1_hd_xpriv_seckey` is called only once: in `p521/src/test_verify.c` (line 181), on a single valid master extended private key. No test ever calls it with `d = 0`, `d >= n`, non-zero top 7 bits in `xpriv->data[80]`, `seckey66 == NULL`, or `xpriv == NULL`, nor verifies that `seckey66` is all zeros after a rejected call.

### Why it matters

There is no new runtime bug on non-overlapping inputs because `p521_hd_validate_xpriv` delegates scalar bounds checking to `p521_scalar_set_b66_seckey` and line 262 clears `seckey66`. However, the entire rejection branch (lines 266-269), both `ARG_CHECK` guards (lines 261 and 263), and the failure-zeroing guarantee have zero test execution.

## FND-122435 — No test or fuzzer passes a corrupted or xpriv-versioned struct to secp521r1_hd_xpub_serialize

- Severity: **informational** · Reviews: 3
- Full record: [FND-122435](https://shrincs.review/findings/FND-122435/)

All four test/fuzz call sites of secp521r1_hd_xpub_serialize (test_verify.c:187, 201, 216; fuzz_p521.c:164) pass only already-validated xpub structs. Zero tests pass a zero-filled, xpriv-versioned, or coordinate-corrupted xpub, leaving lines 333-336 (rejection and out146 zeroing) unexecuted.

### What is happening

This is about the `libsecp521r1` HD unit test and fuzz suite, not the SHRINCS scheme itself. All four calls to `secp521r1_hd_xpub_serialize` in `p521/src/test_verify.c` (lines 187, 201, 216) and `p521/fuzz/fuzz_p521.c` (line 164, gated by a successful `secp521r1_hd_xpub_parse`) pass only already-validated `xpub` structs. No test ever passes a zero-filled `xpub`, an `xpriv` byte payload (`data[6] == 0x00`), or a corrupted 66-byte packed coordinate, leaving the failure and `out146`-zeroing branch (lines 333-336) completely unexecuted.

### Why it matters

There is no new runtime bug on non-overlapping inputs because `p521_hd_validate_xpub` checks the 7-byte header, depth-0 metadata, and packed66 point encoding, and line 334 zeroes `out146`. However, because neither unit tests nor fuzzing ever reach lines 333-336, regressions in rejection or output zeroing would pass CI undetected.
