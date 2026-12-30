# Reproduction — Add edge-case tests for pubkey_negate and the plain compact signature parser

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/p521_impl.h:644-657` (`secp521r1_ec_pubkey_negate`) — FND-120693
- `p521/src/test_verify.c:753-778` (`illegal-argument callback test block`) — FND-120693
- `p521/src/test_verify.c:840-845` (`sole secp521r1_ec_pubkey_negate test call`) — FND-120693
- `p521/src/p521_impl.h:389-408` (`secp521r1_ecdsa_signature_parse_compact: ret &= !overflow at L399 and L401, memset at L405`) — FND-126360
- `p521/fuzz/fuzz_p521.c:94-120` (`selector 1: the round-trip call at L104 and the arbitrary-input call at L115 behind the 262-byte gat`) — FND-126360

## Suggested fix for FND-120693

Add `zero_pk` and `NULL` checks for `secp521r1_ec_pubkey_negate` inside the illegal-argument callback block in `p521/src/test_verify.c` lines 753-778, asserting return `0`, incremented `illegal_cnt`, and all-zero `zero_pk` output.

## Suggested fix for FND-126360

One unit test that feeds the parser 132 bytes of 0xff, expects zero back, and reads the signature
afterwards to confirm it was cleared.
