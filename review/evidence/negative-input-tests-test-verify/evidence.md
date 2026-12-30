# Recorded evidence — Add negative-input tests for key parsing, secret-key bounds and silent-payments labels

Question: Should test_verify.c reject malformed 66-byte labels and out-of-range secret keys on every entry point, and check that a failed pubkey parse zeroes its output?

## FND-154202 — No test checks secp521r1_silentpayments_recipient_label_parse rejecting malformed 66-byte labels

- Severity: **informational** · Reviews: 4
- Full record: [FND-154202](https://shrincs.review/findings/FND-154202/)

Across p521/src/test_verify.c, tests.c, and ctime_tests.c, secp521r1_silentpayments_recipient_label_parse is called only once (test_verify.c line 512, expecting 1 on a valid round-trip), with zero negative tests rejecting malformed 66-byte encodings (reserved 0x7e bits, x >= p, or off-curve x).

### What is happening

This finding is about `libsecp521r1`'s Silent Payments tests rather than SHRINCS itself. Across `test_verify.c`, `tests.c`, and `ctime_tests.c`, `secp521r1_silentpayments_recipient_label_parse` is called only once—at `test_verify.c` line 512, asserting `== 1` on a valid serialized label. No deterministic test passes a malformed 66-byte label (such as non-zero `0x7e` reserved bits, `x >= p`, or an off-curve coordinate) to confirm rejection (`== 0`) and zeroed output.

### Why it matters

While `p521_eckey_pubkey_parse` currently rejects malformed `packed66` encodings, having zero negative tests for `secp521r1_silentpayments_recipient_label_parse` leaves its error path, zero-on-failure behavior, and canonical `packed66` enforcement unprotected against future regressions.

## FND-154529 — No shipped test checks that secp521r1_ec_pubkey_parse zeroes output pubkey after rejecting a 66-byte key

- Severity: **informational** · Reviews: 3
- Full record: [FND-154529](https://shrincs.review/findings/FND-154529/)

In rbitcoin-org/libsecp521r1, secp521r1_ec_pubkey_parse zeroes *pubkey at p521_impl.h line 282, but none of the negative parse tests in test_verify.c (lines 857-862, 768, 871-875, 127) or tests.c (0 calls) pre-fill or inspect the output pubkey to verify zeroing after a rejected 66-byte parse.

### What is happening

This finding is about `libsecp521r1`'s test coverage rather than SHRINCS itself. Neither `p521/src/test_verify.c` (11 occurrences) nor `p521/src/tests.c` (0 occurrences) ever checks that the output `secp521r1_pubkey` is zeroed after `secp521r1_ec_pubkey_parse` returns `0`. At lines 857–862, the loop reuses `pk_out` without pre-filling a non-zero sentinel or comparing `pk_out.data` against zeros after rejection; line 768 (`parse_fn(ctx, &pk_t, NULL, 66) == 0`) and lines 871–875 similarly check only the return value.

### Why it matters

If `memset(pubkey, 0, sizeof(*pubkey))` were removed or moved behind an early return (for instance when fixing in-place aliasing), every shipped test would still pass while callers reusing a stack `secp521r1_pubkey` buffer would silently retain stale key bytes on failure.

## FND-154530 — test_verify.c omits its out-of-range 66-byte key set on seven additional secret and tweak entry points

- Severity: **informational** · Reviews: 3
- Full record: [FND-154530](https://shrincs.review/findings/FND-154530/)

In rbitcoin-org/libsecp521r1, test_verify.c applies bad_keys[5][66] (0, n, n+1, 2^521, 2^528-1) only to six entry points (L806-815), omitting some or all out-of-range cases on keypair_tweak_add, seckey/pubkey tweak_add, adaptor_adapt, and all three Silent Payments secret-key entry points.

### What is happening

This finding is about `libsecp521r1`'s negative scalar test coverage rather than SHRINCS itself. Beyond the two multiplicative tweak functions (`ec_seckey_tweak_mul`, `ec_pubkey_tweak_mul`), seven additional public entry points taking 66-byte secrets or tweaks never receive the full `bad_keys[0..4]` set anywhere in `test_verify.c` or `tests.c`:

- `secp521r1_keypair_tweak_add` (lines 729, 775): never tested with any `bad_keys` tweak.
- `secp521r1_ec_seckey_tweak_add` and `secp521r1_ec_pubkey_tweak_add` (lines 824–837): omit `n+1`, `2^521`, `2^528-1` tweaks and omit out-of-range `seckey66`.
- `secp521r1_adaptor_adapt` (line 1071): tests `adaptor_secret = 0` only, omitting all `>= n` values.
- `secp521r1_silentpayments_recipient_label_create` (line 510), `scan_outputs` (lines 530–613), and `sender_create_outputs` (line 593): omit all `>= n` secret/scan keys.

### Why it matters

A regression that silently reduces `>= n` inputs or drops the high-bit check (`2^521`, `2^528-1`) in any of these entry points would pass the shipped test suite undetected.
