# Recorded evidence — Declassify the xpub chain code in hd_xpub_from_xpriv and test derive_pub under ctime

Question: Should secp521r1_hd_xpub_from_xpriv declassify the whole 80-byte public header it emits, including the chain code, so downstream variable-time public derivation passes the constant-time checks without a manual workaround?

## FND-153682 — secp521r1_hd_xpub_from_xpriv omits declassification of chain code before secp521r1_hd_derive_pub

- Severity: **low** · Reviews: 3
- Full record: [FND-153682](https://shrincs.review/findings/FND-153682/)

In rbitcoin-org/libsecp521r1, secp521r1_hd_xpub_from_xpriv declassifies only the derived point and copies 80 secret-derived bytes without declassifying the 64-byte chain code, causing Valgrind constant-time failures when secp521r1_hd_derive_pub feeds it to variable-time p521_eckey_pubkey_tweak_add.

### What is happening

This finding concerns the `rbitcoin-org/libsecp521r1` C library rather than SHRINCS itself. Neither `secp521r1_hd_xpub_from_xpriv` nor `secp521r1_hd_derive_pub` declassifies the 64-byte chain code copied from the secret extended key. Because `secp521r1_hd_master` and hardened `secp521r1_hd_derive_priv` derive that chain code from secret input, it stays classified under Valgrind, so `secp521r1_hd_derive_pub` fails immediately inside variable-time `p521_ecmult`. In `p521/src/ctime_tests.c` (lines 299-302), manual `SECP256K1_CHECKMEM_DEFINE` on the entire extended public key masks this omission.

### Why it matters

Published extended public keys do not expose the parent private scalar, so key secrecy is intact. However, callers using `SECP521R1_CONTEXT_DECLASSIFY` hit immediate Valgrind constant-time failures on normal public derivation, and any wallet keeping an internal chain code private leaks tweak timing.
