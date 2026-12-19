# Recorded evidence — Stop failed pubkey and label serialization from producing a valid P-521 point encoding

Question: Should serialization and comparison failures in the packed66 format avoid writing 0x00^66, which is a valid P-521 point (0, y)?

## FND-106209 — secp521r1_ec_pubkey_cmp aliases failed keys to valid P-521 point (0, y_even) via 0x00^66 zero-fill

- Severity: **low** · Reviews: 2
- Full record: [FND-106209](https://shrincs.review/findings/FND-106209/)

In rbitcoin-org/libsecp521r1, secp521r1_ec_pubkey_cmp fills failed packed66 serializations with 66 zero bytes. Unlike secp256k1, 0x00^66 is the canonical encoding of valid NIST P-521 point (0, y_even), so invalid or NULL keys compare equal to (0, y_even) under a returning illegal_callback.

### What is happening

This finding is about the candidate NIST P-521 C library rbitcoin-org/libsecp521r1, not SHRINCS itself: the all-zero buffer `0x00^66` is not disjoint from valid packed public keys. On NIST P-521, `x = 0` is a valid curve coordinate, so `P0 = (0, y_even)` encodes to `0x00^66`. When a custom `illegal_callback` returns, `secp521r1_ec_pubkey_cmp` returns `0` comparing a NULL or invalid public key against `P0`, and `secp521r1_ec_pubkey_sort` groups non-NULL invalid keys with `P0` while returning `1`.

### Why it matters

Low impact. The default callback aborts, triggering requires invalid or NULL inputs, ordering remains strict weak, and `P0` has unknown discrete log. However, callers using returning callbacks (such as wrappers or fuzzers) silently conflate invalid keys with `P0`.

## FND-106430 — Unchecked packed66 pubkey and label serializers zero-fill on error to valid P-521 point (0, +sqrt(b))

- Severity: **low** · Reviews: 2
- Full record: [FND-106430](https://shrincs.review/findings/FND-106430/)

In rbitcoin-org/libsecp521r1, both secp521r1_ec_pubkey_serialize and secp521r1_silentpayments_recipient_label_serialize omit WARN_UNUSED_RESULT and pre-zero 66-byte outputs to 0x00^66 before validation. On P-521, 0x00^66 is valid curve point (0, +sqrt(b)) and parses back as valid.

### What is happening

This is not about SHRINCS. Unlike `secp256k1` (where `0x00^33` is never a valid compressed key), on NIST P-521 `(0, even sqrt(b))` is a valid curve point whose canonical 66-byte `SECP521R1_EC_PACKED` encoding is `0x00^66` (`p521/README.md`, lines 22-37). Zero-filling failed 66-byte outputs in both unchecked serializers therefore writes a valid curve point that re-parses cleanly through `secp521r1_ec_pubkey_parse` and `secp521r1_silentpayments_recipient_label_parse`.

### Why it matters

Yes, as a defense-in-depth defect. Under a returning `illegal_callback` (as tested in `p521/src/test_verify.c`, lines 753-778), callers that ignore the unchecked return value receive the valid point `(0, +sqrt(b))` instead of an unparseable sentinel. For `secp521r1_silentpayments_recipient_label_serialize`, there is not even an `*outputlen` out-parameter to signal failure.
