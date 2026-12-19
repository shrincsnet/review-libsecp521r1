# Recorded evidence — Make p521_hd_validate_xpriv branchless on secret input

Question: Should p521_hd_validate_xpriv avoid short-circuit memcmp and early returns on opaque xpriv data before the result is declassified?

## FND-107982 — p521_hd_validate_xpriv runs variable-time memcmp and early returns on opaque xpriv before declassify

- Severity: **low** · Reviews: 2
- Full record: [FND-107982](https://shrincs.review/findings/FND-107982/)

In rbitcoin-org/libsecp521r1, p521_hd_validate_xpriv executes short-circuit memcmp and depth==0 branches with early returns on opaque secp521r1_hd_xpriv and in146 before callers call secp521r1_declassify(&ok), contradicting keypair_load parity and escaping ctime_tests.c.

### What is happening

This concerns the HD module in `rbitcoin-org/libsecp521r1`, not SHRINCS itself. Inside `p521_hd_validate_xpriv` (`p521/src/modules/hd/main_impl.h`, lines 81-93), lines 83 and 88 run short-circuiting variable-time `memcmp` on bytes 0-6 and 8-15, and line 86 branches on `xpriv->data[7] == 0` with early returns at lines 84 and 89 skipping `p521_scalar_set_b66_seckey` (line 92), without branchless checks or `secp521r1_declassify`. Unlike `secp521r1_keypair_load` (`p521/src/modules/extrakeys/main_impl.h`, lines 19-22), tainting `&xpriv` or decrypted `in146` trips constant-time checkers on valid keys. `p521/src/ctime_tests.c` (lines 287-307, 440-534) misses this by never tainting `&m` and omitting `xpriv_parse`, `xpriv_serialize`, `xpriv_seckey`, and HD rejection paths.

### Why it matters

The 66-byte private scalar at bytes 80-145 is validated branchlessly by `p521_scalar_set_b66_seckey`, so key secrecy holds on valid keys. Still, opaque-struct and decrypted-buffer tainting fails Valgrind/Checkmem across all five xpriv APIs, valid calls branch on master versus child depth, and invalid inputs expose three distinct timing paths.
