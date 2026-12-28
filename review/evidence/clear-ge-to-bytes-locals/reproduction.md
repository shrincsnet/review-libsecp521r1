# Reproduction — Clear secret-derived coordinate copies in p521_ge_to_bytes

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/group_impl.h`

## Cited source locations

- `p521/src/group_impl.h:865-873` (`p521_ge_to_bytes`) — FND-172478
- `p521/src/p521_impl.h:274-276` (`secp521r1_pubkey_save`) — FND-172478
- `p521/src/modules/silentpayments/main_impl.h:493-510` (`p521_sp_scan_iter_clear`) — FND-172478
- `p521/src/modules/silentpayments/main_impl.h:519-715` (`secp521r1_silentpayments_recipient_scan_outputs`) — FND-172478
- `p521/src/field_9x58_impl.h:274-284` (`p521_fe_impl_get_bytes`) — FND-172478
- `p521/README.md:74-75` (`Explicit stack scrubbing commitment`) — FND-172478
- `p521/doc/silentpayments.md:25-28` (`Silent Payments recipient scanning scrubbing note`) — FND-172478

## Suggested fix for FND-172478

Call `p521_fe_clear(&x);` and `p521_fe_clear(&y);` at the end of `p521_ge_to_bytes` (`p521/src/group_impl.h`, line 872).
