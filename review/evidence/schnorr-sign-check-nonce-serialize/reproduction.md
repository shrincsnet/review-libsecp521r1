# Reproduction — Check the packed-serializer result for the nonce point in schnorrsig_sign

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/schnorrsig/main_impl.h`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:57-82` — FND-288849
- `p521/src/modules/schnorrsig/main_impl.h:120-124` — FND-288849
- `p521/src/modules/schnorrsig/main_impl.h:160-178` — FND-288849
- `p521/src/eckey_impl.h:41-53` — FND-288849
- `p521/src/group_impl.h:113-129` — FND-288849
- `p521/src/p521_impl.h:857-891` — FND-288849

## Suggested fix for FND-288849

Check the serializer's return at line 64, or test p521_gej_is_infinity(&Rj) before line 62 as presign does at line 166, and set ret to 0 so sig132 is zeroed at lines 80-82 without reading r_enc.
