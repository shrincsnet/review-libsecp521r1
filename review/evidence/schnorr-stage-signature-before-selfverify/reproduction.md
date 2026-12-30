# Reproduction — Build signatures in a local buffer before self-verification in Schnorr sign and adaptor presign

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_schnorrsig.h`
- `p521/src/modules/schnorrsig/main_impl.h`
- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:176-194` (`secp521r1_adaptor_presign writing presig132 before L188 adaptor_preverify and zeroing at L192`) — FND-118577
- `p521/src/modules/schnorrsig/main_impl.h:64-83` (`secp521r1_schnorrsig_sign writing sig132 before L77 schnorrsig_verify and zeroing at L81`) — FND-118577
- `p521/include/secp521r1_schnorrsig.h:16-45` (`Public declarations for schnorrsig_sign and adaptor_presign lacking non-aliasing precondition`) — FND-118577
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`Sibling secp521r1_adaptor_adapt using memmove to support overlapping unsigned char * buffers`) — FND-118577
- `p521/src/modules/schnorrsig/main_impl.h:68-95` (`secp521r1_schnorrsig_sign`) — FND-154418
- `p521/src/modules/schnorrsig/main_impl.h:176-209` (`secp521r1_adaptor_presign`) — FND-154418
- `p521/src/p521_impl.h:262-272` (`secp521r1_pubkey_load`) — FND-154418
- `p521/include/secp521r1_schnorrsig.h:18-45` (`secp521r1_schnorrsig_sign, secp521r1_adaptor_presign`) — FND-154418

## Suggested fix for FND-118577

Stage the 132-byte candidate in a local stack buffer during self-verification, copy it to `presig132` or `sig132` only after verification succeeds (zeroing on failure), and clear the local buffer before returning — or explicitly document a non-overlapping buffer precondition in `secp521r1_schnorrsig.h`.

## Suggested fix for FND-154418

Serialize the 132-byte signature into a local stack buffer, run self-verification against that local buffer while all caller inputs remain untouched, copy the verified signature into the caller output pointer only after self-verification passes, and scrub the local buffer before returning.
