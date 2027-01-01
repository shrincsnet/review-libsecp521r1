# Reproduction — Verify Schnorr signature in a temporary buffer before writing to output

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/schnorrsig/main_impl.h`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:60-96` (`secp521r1_schnorrsig_sign`) — FND-377711
- `p521/include/secp521r1_schnorrsig.h:16-25` (`secp521r1_schnorrsig_sign declaration`) — FND-377711
- `bip-schnorr-secp521r1/proofs/rocq-lean4-equiv/Restricted.lean:422-436` (`Restricted.Sign`) — FND-377711

## Suggested fix for FND-377711

Write `r_enc` and `s` into a stack-local temporary 132-byte buffer, run `secp521r1_schnorrsig_verify` on that temporary buffer, copy it into `sig132` only after verification succeeds (otherwise zero `sig132`), and explicitly clear the temporary buffer before returning.
