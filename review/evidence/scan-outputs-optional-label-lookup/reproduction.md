# Reproduction — Allow scan_outputs with a label_context but no label_lookup

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/silentpayments/main_impl.h`

## Cited source locations

- `p521/include/secp521r1_silentpayments.h:199-239` (`secp521r1_silentpayments_recipient_scan_outputs declaration and optional-argument documentation`) — FND-110840
- `p521/src/modules/silentpayments/main_impl.h:550-566` (`secp521r1_silentpayments_recipient_scan_outputs argument validation`) — FND-110840
- `src/util.h:109-113` (`secp256k1_default_illegal_callback_fn calls abort()`) — FND-110840
- `p521/src/p521_impl.h:40-45` (`ARG_CHECK calls illegal_callback and returns 0`) — FND-110840
- `p521/src/test_verify.c:520-533` (`scan_outputs label_lookup test with non-NULL callback and context`) — FND-110840

## Suggested fix for FND-110840

Remove the pairing check, or document a pairing precondition in the header if rejecting the mixed combination is intended. When `label_lookup == NULL`, ignore `label_context` and scan without label lookups.
