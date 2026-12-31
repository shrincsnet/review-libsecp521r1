# Recorded evidence — Add Schnorr tests for NULL aux_rand, sk = n-1 and malformed signature encodings

Question: Should schnorrsig tests cover the aux_rand32 == NULL fallback, sk = n - 1, and boundary R and s encodings in verify?

## FND-120817 — No test verifies p521_schnorr_mask_secret NULL vs zero32 parity or sk = n - 1

- Severity: **informational** · Reviews: 2
- Full record: [FND-120817](https://shrincs.review/findings/FND-120817/)

Every test calling secp521r1_schnorrsig_sign or secp521r1_adaptor_presign passes a non-NULL, non-zero aux_rand32 and a secret key with byte 0 equal to 0x00. Neither the documented aux_rand32 == NULL fallback to 32 zero bytes nor top-bit secret key sk = n - 1 is exercised.

### What is happening

This is a test-coverage gap in `libsecp521r1`. No test calls `secp521r1_schnorrsig_sign` or `secp521r1_adaptor_presign` with `aux_rand32 == NULL`, with 32 zero bytes, or with `sk = n - 1` (leading byte `0x01`). Every signing test passes a non-NULL, non-zero `aux_rand32` and a secret key with leading byte `0x00`.

### Why it matters

The current code handles `NULL` and byte 0 properly, so there is no runtime flaw today. However, a regression breaking deterministic `NULL` handling, `NULL` versus `zero32` parity, or byte-0 masking when bit 520 is set would pass every test undetected.

## FND-120912 — No test covers boundary R or s encodings in secp521r1_schnorrsig_verify

- Severity: **informational** · Reviews: 2
- Full record: [FND-120912](https://shrincs.review/findings/FND-120912/)

Across all pinned tests, secp521r1_schnorrsig_verify has only one negative unit check (test_verify.c:242-243, flipping bit 0 of a valid s). No unit test exercises malformed packed66 R (reserved 0x7e bits, x >= p, off-curve), boundary s (0, n-1, n, high bits), or invalid pubkeys.

### What is happening

This is a test-coverage gap in `libsecp521r1`. Across the entire unit test suite, `secp521r1_schnorrsig_verify` has only a single negative test (`p521/src/test_verify.c`, lines 242-243), which flips bit 0 of byte 131 on a valid signature. That keeps `R` valid and `s < n`, so it only fails the final equation check. No unit test exercises malformed `R` (reserved bits `0x7e`, `x >= p`, off-curve `x`), boundary `s` (`0`, `n - 1`, `n`, or non-zero bits in `sig132[66] & 0xfe`), or an invalid `pubkey`.

### Why it matters

The production parsing checks at lines 109-118 are currently in place, so there is no runtime flaw today. However, because no deterministic test asserts rejection of non-canonical `R` or out-of-range `s`, a future regression relaxing either check would pass the entire test suite undetected (and `p521/fuzz/fuzz_p521.c` line 130 only checks that the return value is `0` or `1`).
