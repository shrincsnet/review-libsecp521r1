# Reproduction — Build adaptor pre-signature in a local buffer and copy out only after verification

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/schnorrsig/main_impl.h`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:181-193` (`secp521r1_adaptor_presign`) — FND-113547
- `p521/src/modules/schnorrsig/main_impl.h:68-82` (`secp521r1_schnorrsig_sign`) — FND-113547
- `p521/src/p521_impl.h:253-257` (`secp521r1_declassify`) — FND-113547

## Suggested fix for FND-113547

Stage the 132-byte candidate `(R, z)` in a local stack buffer, run `secp521r1_adaptor_preverify` on that local buffer, copy to `presig132` only if verification succeeds, and explicitly clear the local buffer on every exit (matching the same hardening in `secp521r1_schnorrsig_sign`, lines 68-82).
