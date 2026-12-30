# Reproduction — Add negative-input tests for key parsing, secret-key bounds and silent-payments labels

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/test_verify.c:509-515` (`Sole deterministic call to secp521r1_silentpayments_recipient_label_parse (positive round-trip only)`) — FND-154202
- `p521/src/modules/silentpayments/main_impl.h:321-334` (`secp521r1_silentpayments_recipient_label_parse implementation`) — FND-154202
- `p521/src/test_verify.c:856-862` (`Sole negative 66-byte packed secp521r1_ec_pubkey_parse loop (checks == 0 only, no pk_out zeroing che`) — FND-154529
- `p521/src/test_verify.c:766-775` (`NULL-input 66-byte parse_fn(ctx, &pk_t, NULL, 66) omits zeroing check on pk_t`) — FND-154529
- `p521/src/p521_impl.h:278-290` (`secp521r1_ec_pubkey_parse zeroing *pubkey at line 282`) — FND-154529
- `p521/src/test_verify.c:791-838` (`bad_keys[5][66] loop covers 6 entry points; tweak_add/mul omit n+1, 2^521, 2^528-1 and bad seckey66`) — FND-154530
- `p521/src/test_verify.c:510-613` (`Silent Payments tests omit bad_keys[1..4] on label_create, scan_outputs, and sender_create_outputs`) — FND-154530
- `p521/src/test_verify.c:1064-1074` (`adaptor_adapt tests adaptor_secret == 0 (bad_keys[0]) only, omitting >= n values`) — FND-154530

## Suggested fix for FND-154202

Add negative test cases after `test_verify.c` line 513 passing malformed 66-byte inputs (each reserved bit `1U << i` for `i = 1..6`, `x = p`, and an off-curve `x` such as `x = 3`) to `secp521r1_silentpayments_recipient_label_parse` and asserting both return value `0` and all-zero `label.data`.

## Suggested fix for FND-154529

In `p521/src/test_verify.c` lines 857–862 and 768, pre-fill `pk_out`/`pk_t` with a non-zero byte pattern (e.g. `0x55`) before each negative `secp521r1_ec_pubkey_parse` call and assert `memcmp(&pk_out, &zero_pk, sizeof(pk_out)) == 0` afterward.

## Suggested fix for FND-154530

Extend the `for (i = 0; i < 5; i++)` `bad_keys` loop in `p521/src/test_verify.c` to invoke all tweak, adaptor, and Silent Payments secret-key entry points with every `bad_keys[i]` value.
