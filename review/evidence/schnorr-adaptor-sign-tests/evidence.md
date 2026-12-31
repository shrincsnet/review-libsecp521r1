# Recorded evidence — Add secret-byte, rejection and failure-zeroing tests for Schnorr and adaptor signing

Question: Should the Schnorr and adaptor signing tests cover full-width secret scalars, invalid inputs, empty messages and output zeroing on failure?

## FND-262917 — Shipped Schnorr and adaptor signature vectors never vary secret scalar bytes 0 to 64

- Severity: **informational** · Reviews: 3
- Full record: [FND-262917](https://shrincs.review/findings/FND-262917/)

Every byte-compared Schnorr and adaptor signing test in libsecp521r1 uses secret scalar 3 (65 leading zero bytes). Omitting, truncating, or permuting secret bytes 0 to 64 inside p521_schnorr_mask_secret still matches every known-answer vector and passes every verify-only test.

### What is happening

This finding is about `libsecp521r1`, not SHRINCS itself. Every byte-comparing known-answer test for Schnorr and adaptor signing in `p521/src/test_verify.c` (lines 224-274) and `p521/tools/reference.py` (lines 422-480) uses only the secret scalar `3`, whose bytes `0` through `64` are all zero. The remaining signing tests in `p521/src/ctime_tests.c` (lines 229-265) and `p521/src/tests_exhaustive_order_impl.h` (lines 206 and 355) check only return status and signature verification, never output bytes.

### Why it matters

The current implementation XORs all 66 bytes properly, so there is no runtime flaw today. However, a regression or port that skips XORing secret bytes `0` through `64`, truncates the secret mask to 32 bytes, or permutes those bytes still reproduces every shipped signature vector bit-for-bit and passes every verification-only test.

## FND-266628 — No shipped test covers input rejection, empty messages, or failure zeroing in Schnorr or adaptor signing

- Severity: **informational** · Reviews: 4
- Full record: [FND-266628](https://shrincs.review/findings/FND-266628/)

All seven test calls to secp521r1_schnorrsig_sign and secp521r1_adaptor_presign pass valid keys and non-empty messages and never assert failure or output zeroing. Deleting the failure memsets, empty-message guard, or load-failure return branches passes every shipped test.

### What is happening

This finding is about `libsecp521r1`, not SHRINCS itself. Across all shipped test files (`p521/src/test_verify.c`, `p521/src/ctime_tests.c`, `p521/src/tests_exhaustive_order_impl.h`, `p521/src/tests.c`, `p521/src/tests_exhaustive.c`, and `p521/fuzz/fuzz_p521.c`), all seven calls to `secp521r1_schnorrsig_sign` and `secp521r1_adaptor_presign` pass valid keys and non-empty messages, and none asserts a `0` return or checks output zeroing on failure.

### Why it matters

Removing the failure output zeroing, deleting the secret key wipe after a bad `adaptor_point`, breaking empty-message (`msg == NULL, msglen == 0`) acceptance, or removing the static-context and load-failure guards passes every shipped test suite.
