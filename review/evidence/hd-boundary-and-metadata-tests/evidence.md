# Recorded evidence — Add HD boundary tests for seed length, depth overflow, scalar range and depth-0 metadata

Question: Should the HD module have tests for its numeric and structural boundaries (seed length, depth 255, the 2^368 scalar boundary, depth-0 metadata)?

## FND-156026 — secp521r1_hd_master lacks seedlen < 32 and seedlen > 64 rejection tests

- Severity: **informational** · Reviews: 2
- Full record: [FND-156026](https://shrincs.review/findings/FND-156026/)

In libsecp521r1 (5576d1da), secp521r1_hd_master is only ever called with seedlen == 64 in p521/src/test_verify.c:176 and p521/src/ctime_tests.c:294. No test exercises seedlen < 32, seedlen == 32, or seedlen > 64.

### What is happening

No test in `p521/src/test_verify.c`, `p521/src/tests.c`, `p521/src/test_link.c`, `p521/src/tests_exhaustive.c`, `p521/src/ctime_tests.c`, or `p521/fuzz/fuzz_p521.c` tests `seedlen == 31`, `seedlen == 32`, or `seedlen == 65`.

### Why it matters

Deleting or loosening the `seedlen < 32 || seedlen > 64` guard passes the entire test suite undetected. Runtime enforcement properly rejects `31` and `65` and accepts `32` and `64`.

## FND-156027 — secp521r1_hd_derive_priv and _derive_pub lack depth == 255 overflow rejection tests

- Severity: **informational** · Reviews: 3
- Full record: [FND-156027](https://shrincs.review/findings/FND-156027/)

In libsecp521r1 (5576d1da), zero tests exercise parent->data[7] == 255 in secp521r1_hd_derive_priv (line 153) or secp521r1_hd_derive_pub (line 222). Deleting either guard allows uint8_t depth wrap to 0 while all tests pass.

### What is happening

No test across any of the five C test files or `p521/fuzz/fuzz_p521.c` passes a depth-`255` parent to either `secp521r1_hd_derive_priv` or `secp521r1_hd_derive_pub`.

### Why it matters

Deleting either guard would wrap `parent->data[7] + 1` from `255` to `0` (creating a forged depth-`0` child key with nonzero parent fingerprint) while leaving the entire test suite green. Current code properly rejects both calls with return value `0`.

## FND-184886 — No HD parse test exercises the +100 shifted xpriv layout or the 2^368 scalar boundary

- Severity: **informational** · Reviews: 3
- Full record: [FND-184886](https://shrincs.review/findings/FND-184886/)

Answer to TASK-931916. At PIN-EXT-ext-libsecp521r1 commit 5576d1da the only test calls to secp521r1_hd_xpriv_parse are test_verify.c:179 on a disjoint master vector and fuzz_p521.c:159 on a disjoint fuzzed buffer. No test builds the +100 shifted layout or uses d = 2^368 - 1, 2^368, 2^368 + 1.

### What is happening

Only two test calls exist: p521/src/test_verify.c:179 and p521/fuzz/fuzz_p521.c:159. Both
parse a buffer into a separate struct and never overlap input and output; the unit test checks
only the master vector and the fuzz case uses the fuzzer buffer. No test builds the shifted
layout or uses the three boundary scalars.

### Why it matters

No runtime defect is claimed. The three inputs mark the boundary between the rejecting case
(2^368 - 1 becomes zero) and two accepting wrong-key cases (2^368 unchanged; 2^368 + 1 altered).
Without a deterministic test, a refactor could change that boundary silently.

## FND-281856 — No shipped test exercises HD depth-0 nonzero metadata rejection or depth>=1 zero-fingerprint acceptance

- Severity: **informational** · Reviews: 3
- Full record: [FND-281856](https://shrincs.review/findings/FND-281856/)

In rbitcoin-org/libsecp521r1, p521_hd_validate_xpriv and p521_hd_validate_xpub enforce zero parent fingerprint and child index only at depth 0 and accept zero metadata at depth >= 1, but zero shipped tests exercise either boundary, leaving both guards mutation-blind.

### What is happening

Zero shipped tests assert either side of this boundary. Across `test_verify.c:168-221`, `ctime_tests.c:287-307`, `tests.c`, `tests_exhaustive.c`, and `tests_exhaustive_order_impl.h`, no test passes a depth-0 key with nonzero `data[8..15]` to verify rejection, nor a nonzero-depth key with zero `data[8..15]` (or any nonzero-depth key to either parser in `test_verify.c`) to verify acceptance. Selector 4 in `fuzz_p521.c:153-169` only checks round-trip serialization on accepted inputs, without asserting metadata rejection or acceptance.

### Why it matters

Yes for canonical-parsing regression safety. Both opposite validator mutations pass every shipped test: deleting lines 86-91 and 99-104 allows malformed depth-0 keys with nonzero parent metadata, whereas forbidding zero `data[8..15]` at depth >= 1 breaks legitimate children whose 4-byte parent fingerprint is `0x00000000` at index 0. Runtime behavior is currently accurate.
