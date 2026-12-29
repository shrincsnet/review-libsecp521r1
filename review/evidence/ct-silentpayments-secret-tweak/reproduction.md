# Reproduction — Use constant-time multiplication and inversion for secret tweaks in Silent Payments and keypair tweaking

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/silentpayments/main_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:406-424` (`p521_fe_impl_inv, p521_fe_impl_inv_var`) — FND-119191
- `p521/src/eckey_impl.h:111-122` (`p521_eckey_pubkey_tweak_add`) — FND-119191
- `p521/src/modules/silentpayments/main_impl.h:103-134` (`p521_sp_create_output_tweak, p521_sp_create_output_pubkey`) — FND-119191
- `p521/src/modules/silentpayments/main_impl.h:460-491` (`p521_sp_check_label_batch`) — FND-119191
- `p521/src/field_21x25_impl.h:380-387` (`field_21x25_impl.h`) — FND-140960
- `p521/src/modinv32_impl.h:453` (`modinv32_impl.h`) — FND-140960
- `p521/src/eckey_impl.h:120` (`eckey_impl.h`) — FND-140960
- `p521/src/modules/extrakeys/main_impl.h:100-116` (`main_impl.h`) — FND-140960

## Suggested fix for FND-119191

Compute `t_k * G` with constant-time `p521_ecmult_gen` (removing line 105 declassification) and convert secret-derived points using constant-time `p521_ge_set_gej` / `p521_fe_inv`, which clears `tmp` and `s` on the stack.

## Suggested fix for FND-140960

Use constant-time scalar multiplication and constant-time field inversion for secret-tweak paths, or reject the static context in keypair tweaking, and correct the review record.
