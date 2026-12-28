# Reproduction — Clear the secret-derived Jacobian point in p521_eckey_pubkey_tweak_add

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/eckey_impl.h`

## Cited source locations

- `p521/src/ecmult_impl.h:235` (`ecmult_impl.h`) — FND-139320
- `p521/src/eckey_impl.h:137` (`eckey_impl.h`) — FND-139320
- `p521/src/modules/silentpayments/main_impl.h:627` (`main_impl.h`) — FND-139320
- `p521/src/modules/hd/main_impl.h:239` (`main_impl.h`) — FND-139320

## Suggested fix for FND-139320

Clear the stack-local Jacobian point with the standard Jacobian-point wipe helper before returning from the additive public-key tweak function, matching the sibling multiplicative tweak implementation.
