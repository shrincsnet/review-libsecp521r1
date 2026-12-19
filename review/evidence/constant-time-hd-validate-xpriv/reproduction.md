# Reproduction — Make p521_hd_validate_xpriv branchless on secret input

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ctime_tests.c`
- `p521/src/modules/hd/main_impl.h`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:81-93` (`p521_hd_validate_xpriv`) — FND-107982
- `p521/src/modules/hd/main_impl.h:120-159` (`secp521r1_hd_xpub_from_xpriv, secp521r1_hd_derive_priv`) — FND-107982
- `p521/src/modules/hd/main_impl.h:264-321` (`secp521r1_hd_xpriv_seckey, secp521r1_hd_xpriv_serialize, secp521r1_hd_xpriv_parse`) — FND-107982
- `p521/include/secp521r1_hd.h:16-19` (`secp521r1_hd_xpriv`) — FND-107982
- `p521/src/modules/extrakeys/main_impl.h:19-22` (`secp521r1_keypair_load (declassification parity)`) — FND-107982
- `p521/src/ctime_tests.c:287-307` (`HD ctime tests`) — FND-107982

## Suggested fix for FND-107982

Accumulate header and depth-0 byte mismatches branchlessly via bitwise XOR/OR, always execute `p521_scalar_set_b66_seckey`, combine with bitwise `&`, clear `d` via `p521_scalar_cmov` on failure, and cover tainted `xpriv`/`in146` and invalid-xpriv rejection in `p521/src/ctime_tests.c`.
