# Reproduction — Make p521_fe_impl_normalize's modulus test branch-free on 9x58

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_9x58_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:43-82` (`p521_fe_impl_normalize (equality tests at line 64)`) — FND-394166
- `p521/src/modules/schnorrsig/main_impl.h:276-330` (`secp521r1_adaptor_extract (normalize check_T at 319-320, public T at 321-322)`) — FND-394166
- `p521/src/modules/silentpayments/main_impl.h:69-88` (`p521_sp_create_shared_secret (normalize ss.x/ss.y at 81-82)`) — FND-394166
- `p521/src/group_impl.h:110-130` (`p521_ge_impl_set_gej via p521_fe_inv (normalize inside fe_impl_inv)`) — FND-394166
- `p521/src/eckey_impl.h:23-80` (`p521_eckey_pubkey_parse_packed and p521_eckey_pubkey_parse (set_bytes_limit on public encodings)`) — FND-394166
- `p521/src/p521_impl.h:262-276` (`secp521r1_pubkey_load (set_bytes_limit and is_zero on pubkey bytes) and secp521r1_pubkey_save`) — FND-394166
- `src/util.h:315-318` (`USE_FORCE_WIDEMUL_INT128_STRUCT`) — FND-394166

## Suggested fix for FND-394166

Write line 64 without C equality, folding each 64-bit word to 32 bits and mapping it to 0 or 1 arithmetically, as the parent record's control did for the neighbouring function. Then no branch depends on the limbs.
