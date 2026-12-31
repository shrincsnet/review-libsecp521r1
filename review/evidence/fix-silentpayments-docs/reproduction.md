# Reproduction — Correct Silent Payments rejection probability and document sender early-exit behavior

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/doc/silentpayments.md`
- `p521/include/secp521r1_silentpayments.h`

## Cited source locations

- `p521/doc/silentpayments.md:9-11` (`Domain-Separated Hashes: rejection if 0 or at least n, probability (2^521 - n)/2^521 below 2^-260`) — FND-160588
- `p521/include/secp521r1_silentpayments.h:25-27` (`module header comment: same formula`) — FND-160588
- `p521/src/modules/silentpayments/main_impl.h:50-66` (`p521_sp_calculate_input_hash_scalar: mask, then reject zero or overflow`) — FND-160588
- `p521/src/modules/silentpayments/main_impl.h:90-110` (`p521_sp_create_output_tweak: mask, then reject zero or overflow`) — FND-160588
- `p521/src/p521_impl.h:600-609` (`secp521r1_ec_pubkey_create_helper: p521_scalar_set_b66_seckey rejects zero and overflow for the sp/l`) — FND-160588
- `p521/src/curves/secp521r1.h:62-64` (`P521_SC_N and P521_SC_NC = 2^521 - n`) — FND-160588
- `p521/include/secp521r1_silentpayments.h:55-88` (`secp521r1_silentpayments_sender_create_outputs public contract`) — FND-132446
- `p521/src/modules/silentpayments/main_impl.h:210-231` (`secp521r1_silentpayments_sender_create_outputs seckey and keypair loops`) — FND-132446
- `p521/doc/silentpayments.md:29-35` (`Silent Payments constant-time scope`) — FND-132446
- `p521/src/modules/extrakeys/main_impl.h:15-38` (`secp521r1_keypair_load failure and ARG_CHECK paths`) — FND-132446

## Suggested fix for FND-160588

Write the probability as (2^521 - n + 1) / 2^521 in both places, or say "about (2^521 - n) / 2^521".

## Suggested fix for FND-132446

State that the function stops at the first invalid seckey or keypair, skips later entries, performs position-dependent work before failure, and returns no index. Validating every entry before choosing the result would be a behavioral change if uniform failure work were desired, not a documentation fix for the current contract.
