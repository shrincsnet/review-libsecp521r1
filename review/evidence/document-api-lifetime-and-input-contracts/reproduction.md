# Reproduction — Document callback pointer lifetime and public-input precondition

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_silentpayments.h`
- `p521/src/scalar.h`

## Cited source locations

- `p521/src/modules/silentpayments/main_impl.h:460-491` (`p521_sp_check_label_batch`) — FND-118094
- `p521/include/secp521r1_silentpayments.h:180-189` (`secp521r1_silentpayments_label_lookup`) — FND-118094
- `p521/src/test_verify.c:465-476` (`sp_test_lookup`) — FND-118094
- `p521/src/scalar.h:36-42` (`p521_scalar_inverse_var declaration`) — FND-174629
- `p521/src/ctime_tests.c:199-210` (`ECDSA constant-time taint coverage`) — FND-174629
- `p521/README.md:60-69` (`security highlights`) — FND-174629

## Suggested fix for FND-118094

Add the upstream lifetime sentence to the port's callback documentation, adapted to 66-byte tweaks, and state that the returned pointer must not point into `label66`.

## Suggested fix for FND-174629

Document the public-input precondition beside the declaration and add a focused taint test or static check that fails when a classified scalar reaches `p521_scalar_inverse_var`. Keep secret scalar paths on the constant-time inverse.
