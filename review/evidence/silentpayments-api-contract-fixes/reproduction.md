# Reproduction — Make Silent Payments error and empty-input behavior match the header

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_silentpayments.h`
- `p521/src/modules/silentpayments/main_impl.h`

## Cited source locations

- `p521/include/secp521r1_silentpayments.h:55-88` (`secp521r1_silentpayments_sender_create_outputs documentation and declaration`) — FND-108602
- `p521/src/modules/silentpayments/main_impl.h:157-292` (`secp521r1_silentpayments_sender_create_outputs`) — FND-108602
- `p521/src/p521_impl.h:40-45` (`ARG_CHECK returns 0 after the illegal callback`) — FND-108602
- `p521/include/secp521r1_silentpayments.h:207-221` — FND-112413
- `p521/src/modules/silentpayments/main_impl.h:541-565` — FND-112413
- `p521/src/modules/silentpayments/main_impl.h:705-714` — FND-112413

## Suggested fix for FND-108602

Clear every non-missing output before any other argument check, including the context check, as the key-pair constructor does. Alternatively, state in the header that outputs are cleared only once the output array and recipients have been accepted.

## Suggested fix for FND-112413

Add a sentence beside the length parameter. A scan requires at least one transaction output to succeed. With zero outputs and otherwise valid arguments, the function sets the match count to zero and returns zero. Keep the rules allowing null pointers for the two empty arrays.
