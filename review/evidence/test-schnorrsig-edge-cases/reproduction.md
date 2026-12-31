# Reproduction — Add Schnorr tests for NULL aux_rand, sk = n-1 and malformed signature encodings

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:12-55` (`p521_schnorr_mask_secret and secp521r1_schnorrsig_sign`) — FND-120817
- `p521/include/secp521r1_schnorrsig.h:16-45` (`secp521r1_schnorrsig_sign and secp521r1_adaptor_presign declarations`) — FND-120817
- `p521/src/test_verify.c:223-274` (`test_roasbeef_vectors Schnorr and adaptor test block`) — FND-120817
- `p521/src/ctime_tests.c:150-163` (`run_api_ctime_tests key and aux32 setup`) — FND-120817
- `p521/src/tests_exhaustive_order_impl.h:191-210` (`ex_test_ecdsa_schnorr`) — FND-120817
- `p521/src/modules/schnorrsig/main_impl.h:98-125` (`secp521r1_schnorrsig_verify`) — FND-120912
- `p521/src/test_verify.c:238-245` (`test_roasbeef_vectors schnorrsig_verify test`) — FND-120912
- `p521/fuzz/fuzz_p521.c:123-134` (`fuzz_p521 case 2 schnorrsig_verify`) — FND-120912

## Suggested fix for FND-120817

Add tests in `p521/src/test_verify.c` calling `secp521r1_schnorrsig_sign` and `secp521r1_adaptor_presign` with `NULL` and 32 zero bytes to assert identical 132-byte outputs, plus a test with `sk = n - 1`.

## Suggested fix for FND-120912

Add negative unit tests in `p521/src/test_verify.c` calling `secp521r1_schnorrsig_verify` with non-zero `R` reserved bits (`sig132[0] |= 0x02`), `R` with `x = p`, off-curve `R`, `s = n`, `s = n + 1`, `sig132[66] = 0x02`, and a zeroed `pubkey`, asserting return `0` for each, plus a boundary `s = 0` check.
