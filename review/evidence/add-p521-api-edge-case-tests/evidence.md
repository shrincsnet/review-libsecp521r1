# Recorded evidence — Add edge-case tests for pubkey_negate and the plain compact signature parser

Question: Should pubkey_negate failure paths and the compact signature parse overflow path be covered by unit tests?

## FND-120693 — No test checks secp521r1_ec_pubkey_negate on zero_pk, NULL, or malformed pubkeys

- Severity: **informational** · Reviews: 2
- Full record: [FND-120693](https://shrincs.review/findings/FND-120693/)

In rbitcoin-org/libsecp521r1, secp521r1_ec_pubkey_negate correctly rejects an all-zero pubkey via secp521r1_pubkey_load and zeroes it (p521_impl.h:644-657), but is called only once in all tests (test_verify.c:842, on a valid pubkey), leaving its entire failure and illegal_callback path untested.

### What is happening

This finding is about a test-coverage gap in `rbitcoin-org/libsecp521r1`. Although `secp521r1_ec_pubkey_negate` currently rejects an all-zero `zero_pk` via `secp521r1_pubkey_load` (`illegal_callback`, returning `0` with `pubkey` zeroed), `secp521r1_ec_pubkey_negate` is called only once in the entire repository test suite (`p521/src/test_verify.c` line 842, on a valid key). No test ever passes `zero_pk`, a malformed public key, or `NULL` to `secp521r1_ec_pubkey_negate`.

### Why it matters

Yes for regression coverage of a public key-manipulation API. Because `secp521r1_ec_pubkey_negate` has zero negative test calls, a regression omitting `secp521r1_pubkey_load` validation or failing to zero an invalid `pubkey` on error would pass the entire test suite undetected.

## FND-126360 — The plain compact parser's overflow path needs 262 bytes and no harness can deliver more than 255

- Severity: **informational** · Reviews: 3
- Full record: [FND-126360](https://shrincs.review/findings/FND-126360/)

No file in the 69-blob src tree calls secp521r1_ecdsa_signature_parse_compact. Its only callers are two in the fuzz harness: one is fed the serialization of an already-parsed signature, the other takes arbitrary bytes behind a 262-byte gate neither fuzz configuration can satisfy.

### What is happening

This is about libsecp521r1, not about SHRINCS. No test does, and no test can. The directory holding
the unit tests contains no call of the function at all. The harness calls it twice. One is handed
the serialization of a signature that already parsed, so its scalars are below the order by
construction. The other takes arbitrary bytes but sits behind a test demanding 262 bytes of input,
and neither fuzz configuration the project ships can produce more than 255.

### Why it matters

As a measurement. The rejection reads correctly and an honest caller never meets it. What the
measurement shows is that this path is not reached by anything in the tree, so a change that broke it
would pass every check, and the gap is wider than for the recoverable twin, which at least has a
valid-input round-trip in the unit tests.
