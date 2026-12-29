# Reproduction — Declassify the xpub chain code in hd_xpub_from_xpriv and test derive_pub under ctime

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ctime_tests.c`
- `p521/src/modules/hd/main_impl.h`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:108-137` (`secp521r1_hd_xpub_from_xpriv`) — FND-153682
- `p521/src/modules/hd/main_impl.h:211-255` (`secp521r1_hd_derive_pub`) — FND-153682
- `p521/src/ctime_tests.c:287-307` (`run_api_ctime_tests HD block`) — FND-153682
- `p521/src/eckey_impl.h:111-122` (`p521_eckey_pubkey_tweak_add`) — FND-153682
- `p521/src/ecmult_impl.h:207-256` (`p521_ecmult`) — FND-153682

## Suggested fix for FND-153682

Call `secp521r1_declassify(ctx, xpub->data, 80)` after the copy in `secp521r1_hd_xpub_from_xpriv`, remove the manual `SECP256K1_CHECKMEM_DEFINE(&mp, sizeof(mp))` workaround in `p521/src/ctime_tests.c` (line 301), and test `secp521r1_hd_derive_pub` there.
