# Reproduction — Zero outputs on every failure path in hd_key_id and the HD serializers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/hd/main_impl.h`
- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:35-45` (`main_impl.h`) — FND-118600
- `p521/src/p521_impl.h:262-272` (`p521_impl.h`) — FND-118600
- `p521/src/field_impl.h:176-187` (`field_impl.h`) — FND-118600
- `p521/include/secp521r1_hd.h:57-62` (`secp521r1_hd.h`) — FND-118600
- `p521/src/modules/hd/main_impl.h:328-339` (`secp521r1_hd_xpub_serialize`) — FND-137626
- `p521/src/modules/hd/main_impl.h:275-304` (`secp521r1_hd_xpub_pubkey and hd_xpriv_serialize`) — FND-137626
- `p521/src/p521_impl.h:40-45` (`ARG_CHECK macro`) — FND-137626
- `p521/include/secp521r1_hd.h:71-101` (`HD API declarations`) — FND-137626
- `p521/src/test_verify.c:753-778` (`illegal-argument callback tests`) — FND-137626

## Suggested fix for FND-118600

Zero the 32-byte output buffer with memset before returning failure in secp521r1_hd_key_id, or narrow the audit claim to exclude this function.

## Suggested fix for FND-137626

Zero the output before the null-source argument check (or restructure the check so failure clears it), and add tests invoking both serializers and the public-key extractor with NULL arguments under a counting returning callback.
