# Reproduction — Fix adaptor_extract aliasing and validate packed R in adapt/extract

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/schnorrsig/main_impl.h`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:276-338` (`secp521r1_adaptor_extract`) — FND-108449
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`secp521r1_adaptor_adapt (alias-safe sibling comparison)`) — FND-108449
- `p521/include/secp521r1_schnorrsig.h:57-73` (`secp521r1_adaptor_extract declaration`) — FND-108449
- `p521/src/scalar_impl.h:209-224` (`p521_scalar_set_b66`) — FND-108449
- `p521/src/modules/schnorrsig/main_impl.h:276-338` (`secp521r1_adaptor_extract`) — FND-112572
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`secp521r1_adaptor_adapt`) — FND-112572
- `p521/include/secp521r1_schnorrsig.h:57-73` (`secp521r1_adaptor_adapt and secp521r1_adaptor_extract declarations`) — FND-112572
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`secp521r1_adaptor_adapt missing packed66 R parse`) — FND-110398
- `p521/src/modules/schnorrsig/main_impl.h:276-338` (`secp521r1_adaptor_extract missing packed66 R parse`) — FND-110398
- `p521/src/modules/schnorrsig/main_impl.h:109-115` (`secp521r1_schnorrsig_verify packed66 R parse`) — FND-110398
- `p521/src/modules/schnorrsig/main_impl.h:224-230` (`secp521r1_adaptor_preverify packed66 R parse`) — FND-110398
- `p521/include/secp521r1_schnorrsig.h:57-73` (`adaptor_adapt and adaptor_extract declarations`) — FND-110398
- `p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed packed66 validation`) — FND-110398

## Suggested fix for FND-108449

Remove line 286's premature `memset` and zero `adaptor_secret66` only on early failure exits (lines 292, 303), relying on line 331's `secp256k1_memczero` on the main path.

## Suggested fix for FND-112572

Read R, s, and z into locals (after validating arguments and adaptor_point) before modifying adaptor_secret66, then zero adaptor_secret66 only on failure return paths and at line 331.

## Suggested fix for FND-110398

Call `p521_eckey_pubkey_parse_packed` on `presig132[0..65]` in both functions before using R, returning 0 and zeroing the output on failure.
