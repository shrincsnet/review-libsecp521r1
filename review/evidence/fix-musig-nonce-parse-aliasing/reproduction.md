# Reproduction — Parse MuSig nonces before clearing the output buffer

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/musig/main_impl.h`
- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed`) — FND-160409
- `p521/src/eckey_impl.h:41-53` (`p521_eckey_pubkey_serialize_packed`) — FND-160409
- `p521/src/group_impl.h:290-310` (`p521_ge_impl_set_xo_var and p521_ge_set_xo_var`) — FND-160409
- `p521/src/curves/secp521r1.h:40` (`P521_B_LIMBS`) — FND-160409
- `p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed`) — FND-178421
- `p521/src/group_impl.h:290-310` (`p521_ge_impl_set_xo_var and p521_ge_set_xo_var`) — FND-178421
- `p521/src/group_impl.h:895-903` (`p521_ge_to_bytes_ext`) — FND-178421
- `p521/src/curves/secp521r1.h:40` (`P521_B_LIMBS`) — FND-178421

## Suggested fix for FND-160409

Parse `in132` into local points before clearing `nonce`, as the parse does for its own stack temporaries, or document a non-overlap requirement between `nonce` and `in132`.

## Suggested fix for FND-178421

Parse `in132` into local points before clearing `nonce`, or document a non-overlap requirement between `nonce` and `in132`.
