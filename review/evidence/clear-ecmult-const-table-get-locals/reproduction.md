# Reproduction — Clear secret-derived sign and index locals in ecmult_const table lookup

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_const_impl.h`

## Cited source locations

- `p521/src/ecmult_const_impl.h:41-58` (`p521_ecmult_const_table_get`) — FND-159436
- `p521/src/ecmult_const_impl.h:60-124` (`p521_ecmult_const`) — FND-159436
- `p521/src/modules/silentpayments/main_impl.h:69-88` (`p521_sp_create_shared_secret`) — FND-159436
- `p521/README.md:74-75` (`Security Highlights, explicit stack scrubbing bullet`) — FND-159436
- `p521/src/modules/silentpayments/main_impl.h:584-605` (`secp521r1_silentpayments_recipient_scan_outputs`) — FND-159436

## Suggested fix for FND-159436

Clear `negative` and `index` before returning (for example `secp256k1_memclear_explicit` on both), or state that helper frames fall outside the README's scrubbing claim.
