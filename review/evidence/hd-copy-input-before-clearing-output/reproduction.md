# Reproduction — Copy HD inputs into locals before clearing outputs

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_hd.h`
- `p521/src/modules/hd/main_impl.h`
- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:257-273` (`secp521r1_hd_xpriv_seckey`) — FND-119281
- `p521/src/modules/hd/main_impl.h:81-93` (`p521_hd_validate_xpriv`) — FND-119281
- `p521/src/scalar_impl.h:226-233` (`p521_scalar_set_b66_seckey`) — FND-119281
- `p521/include/secp521r1_hd.h:16-69` (`secp521r1_hd_xpriv, secp521r1_hd_xpriv_seckey prototype`) — FND-119281
- `p521/include/secp521r1.h:246-256` (`secp521r1_ecdsa_signature_normalize (only aliasing remark in the public headers)`) — FND-119281
- `p521/vectors/roasbeef_packed66/hd.txt:5` (`hd/master.private`) — FND-119281
- `p521/src/modules/hd/main_impl.h:306-326` (`secp521r1_hd_xpriv_parse`) — FND-121213
- `p521/src/modules/hd/main_impl.h:81-93` (`p521_hd_validate_xpriv`) — FND-121213
- `p521/include/secp521r1_hd.h:16-24` (`secp521r1_hd_xpriv layout`) — FND-121213
- `p521/src/scalar_impl.h:209-233` (`p521_scalar_set_b66 and p521_scalar_set_b66_seckey`) — FND-121213
- `p521/vectors/roasbeef_packed66/hd.txt:1-6` (`hd/master.private`) — FND-121213
- `p521/src/modules/hd/main_impl.h:108-137` (`secp521r1_hd_xpub_from_xpriv`) — FND-121216
- `p521/src/modules/hd/main_impl.h:81-93` (`p521_hd_validate_xpriv`) — FND-121216
- `p521/include/secp521r1_hd.h:16-39` (`Extended key layouts and secp521r1_hd_xpub_from_xpriv declaration`) — FND-121216
- `p521/src/scalar_impl.h:209-233` (`p521_scalar_set_b66 and p521_scalar_set_b66_seckey`) — FND-121216
- `p521/vectors/roasbeef_packed66/hd.txt:1-6` (`hd/master.private`) — FND-121216
- `p521/src/modules/hd/main_impl.h:341-354` (`secp521r1_hd_xpub_parse`) — FND-121219
- `p521/src/modules/hd/main_impl.h:95-106` (`p521_hd_validate_xpub`) — FND-121219
- `p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed`) — FND-121219
- `p521/include/secp521r1_hd.h:21-24` (`secp521r1_hd_xpub layout`) — FND-121219
- `p521/src/curves/secp521r1.h:34-44` (`P-521 field and curve constants`) — FND-121219
- `p521/src/test_verify.c:598-610` (`Packed zero public-key parsing checks`) — FND-121219
- `p521/src/modules/hd/main_impl.h:108-137` (`secp521r1_hd_xpub_from_xpriv`) — FND-154100
- `p521/src/modules/hd/main_impl.h:81-93` (`p521_hd_validate_xpriv`) — FND-154100
- `p521/include/secp521r1_hd.h:16-50` (`secp521r1_hd_xpriv, secp521r1_hd_xpub, secp521r1_hd_xpub_from_xpriv`) — FND-154100

## Suggested fix for FND-119281

Validate first and copy the scalar into a local 66-byte buffer before writing seckey66, as the derivation functions already build into a local copy. Or state in the header that seckey66 must not overlap the extended key.

## Suggested fix for FND-121213

Copy the input into the existing local temporary before clearing the output, and clear the output only when validation fails. That preserves the zero-on-failure behaviour without modifying the input first.

## Suggested fix for FND-121216

Validate and decode the private key into locals before clearing the output, and clear the output only on failure. A documented prohibition would also need to cover raw-buffer overlays, not just separately typed objects.

## Suggested fix for FND-121219

Copy the input to the local temporary before clearing the output, and clear the output only on validation failure. The function already has the temporary needed for this ordering.

## Suggested fix for FND-154100

Build the output in a local `secp521r1_hd_xpub out` struct and copy `*xpub = out` only after validation and derivation succeed (matching `secp521r1_hd_derive_priv` at lines 187-196), or zero `xpub` only after `xpriv` has been fully copied and validated.
