# Reproduction — Document and test failure-output behavior for secret-key functions

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1.h`
- `p521/src/ctime_tests.c`

## Cited source locations

- `p521/src/ctime_tests.c:440-533` (`bad-key loop: zero checks on the two signatures only`) — FND-126140
- `p521/src/p521_impl.h:519-628` (`sign_inner cmov to zero, ecdsa_sign, pubkey_create memczero`) — FND-126140
- `p521/src/modules/extrakeys/main_impl.h:40-61` (`secp521r1_keypair_create memczero`) — FND-126140
- `p521/src/modules/silentpayments/main_impl.h:157-593` (`sender and label clears, scan early return on a bad secret`) — FND-126140
- `p521/include/secp521r1_silentpayments.h:55-239` (`zeroed on error and Zeroed on failure`) — FND-126140
- `p521/src/test_verify.c:672-676` (`ellsq_xdh prefix NULL checked for return 0 only`) — FND-126140
- `p521/src/ctime_tests.c:182-197` (`run_api_ctime_tests (valid-only seckey negate/tweak_add/tweak_mul)`) — FND-157416
- `p521/src/ctime_tests.c:440-534` (`run_api_ctime_tests (section 10 bad_keys loop omitting seckey negate and tweaks)`) — FND-157416
- `p521/src/p521_impl.h:630-726` (`secp521r1_ec_seckey_negate, secp521r1_ec_seckey_tweak_add, secp521r1_ec_seckey_tweak_mul`) — FND-157416
- `p521/src/test_verify.c:783-838` (`test_negative_and_boundary_apis (omits invalid seckey for tweak_add/tweak_mul and all failure zero c`) — FND-157416
- `p521/src/eckey_impl.h:106-128` (`p521_eckey_privkey_tweak_add, p521_eckey_privkey_tweak_mul`) — FND-157416
- `p521/src/scalar_impl.h:209-332` (`p521_scalar_set_b66, p521_scalar_set_b66_seckey, p521_scalar_get_b66, p521_scalar_add, p521_scalar_m`) — FND-157416
- `p521/src/ctime_tests.c:92-108` — FND-210143
- `p521/src/scalar_impl.h:269-286` — FND-210143
- `p521/src/scalar_impl.h:28-42` — FND-210143
- `p521/src/tests.c:338-352` — FND-210143
- `src/checkmem.h:73-100` — FND-210143
- `src/checkmem.h:47-65` — FND-210143

## Suggested fix for FND-126140

State both patterns in the headers. Assert zeros where the code already clears, and assert the scalar-one hash for `secp521r1_ecdh` and `secp521r1_ellsq_xdh`. Clearing those two buffers would drop bytes `hashfp` is documented to write.

## Suggested fix for FND-157416

Add all three secret-key functions to `p521/src/ctime_tests.c` section 10 for invalid keys, out-of-range tweaks, zero multiplicative tweaks, and zero-sum additive tweaks, and assert 66 zero output bytes after every failing call in `ctime_tests.c` and `test_verify.c`.

## Suggested fix for FND-210143

Add a known-answer case to p521/src/ctime_tests.c that decodes a secret r=2^512-1, calls p521_scalar_cadd_bit at bit 0 with the secret flag, defines the result as public, and checks d[0..7]=0 and d[8]=1. Keep the existing call.
