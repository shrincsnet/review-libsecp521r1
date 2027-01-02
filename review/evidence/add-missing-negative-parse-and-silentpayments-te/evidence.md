# Recorded evidence — Add missing negative tests for pubkey parsing and Silent Payments failure paths

Question: Should the public test suite assert that secp521r1_ec_pubkey_parse rejects x = p, x = 2^521 and y = p in every SEC1 encoding, and that failed Silent Payments calls clear their outputs?

## FND-384656 — Public pubkey parse tests omit SEC1 x = p and x = 2^521 boundary rejection

- Severity: **informational** · Reviews: 2
- Full record: [FND-384656](https://shrincs.review/findings/FND-384656/)

libsecp521r1 public-parse tests assert packed66 reserved-bit and hybrid-parity rejection, but omit x=p and x=2^521 rejection in SEC1 67/133 branches. Those values appear only in field/group unit tests; Wycheproof x=p rows use parse-or-ECDH assertions and stay off-curve after reduction.

### What is happening

This finding is about `libsecp521r1`, not about SHRINCS itself. The tests do not call the public `secp521r1_ec_pubkey_parse` entry with `x = p = 2^521 - 1` or `x = 2^521` for the 67-byte compressed or 133-byte uncompressed/hybrid branches and assert rejection. Only field-level checks in `p521/src/tests.c` (lines 101-125) and an internal 132-byte point decoder check (lines 515-520) pass those values.

### Why it matters

The parser is correct today. If either SEC1 branch were changed to reduce x modulo p by replacing the limit check at lines 60 or 66-68 with `p521_fe_set_bytes_mod`, the suite would still pass: compressed `x = p` would decode as x = 0, and the only public-parse vectors with 133-byte `x = p` are off-curve after reduction and use a parse-or-ECDH assertion. This range requirement lacks a deterministic public-API regression test.

## FND-384622 — Silent Payments failure tests assert only the return value; no exhaustive-order suite calls the module

- Severity: **informational** · Reviews: 3
- Full record: [FND-384622](https://shrincs.review/findings/FND-384622/)

test_verify.c drives five tampered prevouts_summary scans and one invalid-seckey sender with outputs prefilled from a prior success, but checks only the return value. Three mutants of that clearing pass the whole suite. EXHAUSTIVE_TEST_ORDER 7, 17 and 61 binaries link it and never call it.

### What is happening

No binary built with `EXHAUSTIVE_TEST_ORDER` 7, 17 or 61 calls a single silent-payments function, and the full-order tests that do drive the data-validation failures assert only `== 0`. Nothing reads back the outputs those failures are supposed to have cleared.

### Why it matters

Three one-line deletions of the clearing pass the entire pinned suite. A refactor that moves validation ahead of the clearing, or drops a `memset`, would silently break a documented contract for every caller that keeps a found-output array across attempts, and no test would notice.
