# Reproduction — Add non-NULL argument checks to the internal keypair loader

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/extrakeys/main_impl.h`

## Cited source locations

- `p521/src/modules/extrakeys/main_impl.h:12-38` — FND-322704
- `p521/include/secp521r1.h:10-13` — FND-322704
- `p521/src/p521_impl.h:40-58` — FND-322704
- `p521/src/p521_impl.h:253-272` — FND-322704
- `p521/src/modules/schnorrsig/main_impl.h:37-45` — FND-322704
- `p521/src/modules/schnorrsig/main_impl.h:135-145` — FND-322704
- `p521/src/modules/extrakeys/main_impl.h:40-92` — FND-322704
- `p521/src/p521_impl.h:823-840` — FND-322704
- `p521/src/modules/silentpayments/main_impl.h:176-191` — FND-322704
- `p521/src/modules/silentpayments/main_impl.h:221-225` — FND-322704

## Suggested fix for FND-322704

Add a verification check for a non-NULL context and argument checks for a non-NULL keypair and output point at the top of the loader, matching its sibling entry points, and state the caller requirement beside the comment.
