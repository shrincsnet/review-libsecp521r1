# Reproduction — Do not abort recipient_scan_outputs when spend_pubkey + t_k*G is infinity

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/silentpayments/main_impl.h`
- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/silentpayments/main_impl.h:607-635` (`secp521r1_silentpayments_recipient_scan_outputs (unconditional abort and found_outputs wipe at L627-`) — FND-161291
- `p521/src/modules/silentpayments/main_impl.h:90-134` (`p521_sp_create_output_tweak (SHAKE256 sp/sharedsecret independent of B_spend) and p521_sp_create_out`) — FND-161291
- `p521/src/eckey_impl.h:111-122` (`p521_eckey_pubkey_tweak_add (returns 0 at L117-119 when pt is infinity)`) — FND-161291
- `p521/include/secp521r1_silentpayments.h:199-239` (`secp521r1_silentpayments_recipient_scan_outputs documented return contract`) — FND-161291

## Suggested fix for FND-161291

When `B_spend + t_k*G` is infinity at line 627, do not abort or clear `found_outputs[0..k-1]`. Skip the unlabeled match, test `tx_outputs[j]` directly against `label_lookup`, and otherwise end the loop returning `1` with `*n_found_outputs = k`.
