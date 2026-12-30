# Reproduction — Test keypair_tweak_add with zero, out-of-range and negating tweaks

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/extrakeys/main_impl.h:82-127` (`secp521r1_keypair_tweak_add`) — FND-119909
- `p521/src/test_verify.c:775-838` (`test_negative_and_boundary_apis (tweak boundary block)`) — FND-119909
- `p521/src/tests_exhaustive_order_impl.h:267-281` (`exhaustive keypair_tweak_add loop`) — FND-119909
- `p521/src/ctime_tests.c:280-285` (`run_api_ctime_tests (keypair_tweak_add)`) — FND-119909
- `p521/src/p521_impl.h:660-708` (`secp521r1_ec_seckey_tweak_add_helper and secp521r1_ec_pubkey_tweak_add_helper`) — FND-119909

## Suggested fix for FND-119909

Extend `test_negative_and_boundary_apis` in `p521/src/test_verify.c` lines 820-838 to call `secp521r1_keypair_tweak_add` with `zero66` (asserting return `1` and unchanged keypair), `bad_keys[1]` (`n`), and `neg_sk` (`-sk`), asserting return `0` and all-zero `kp.data` on both failure cases.
