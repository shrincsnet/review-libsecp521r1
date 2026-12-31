# Reproduction — Add secret-byte, rejection and failure-zeroing tests for Schnorr and adaptor signing

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:12-55` (`p521_schnorr_mask_secret and secp521r1_schnorrsig_sign`) — FND-262917
- `p521/src/modules/schnorrsig/main_impl.h:127-160` (`secp521r1_adaptor_presign calling p521_schnorr_mask_secret`) — FND-262917
- `p521/src/test_verify.c:223-274` (`test_roasbeef_vectors Schnorr and adaptor KATs using sk3 = 3`) — FND-262917
- `p521/src/ctime_tests.c:150-158` (`run_api_ctime_tests key setup`) — FND-262917
- `p521/src/ctime_tests.c:222-265` (`run_api_ctime_tests verify-only schnorrsig_sign and adaptor_presign checks`) — FND-262917
- `p521/src/tests_exhaustive_order_impl.h:191-210` (`ex_test_ecdsa_schnorr verify-only small-scalar signing`) — FND-262917
- `p521/src/tests_exhaustive_order_impl.h:341-366` (`ex_test_modules block 3 verify-only small-scalar adaptor presigning`) — FND-262917
- `p521/tools/reference.py:420-485` (`check_all Schnorr and adaptor vector assertions using d = 3`) — FND-262917
- `p521/src/modules/schnorrsig/main_impl.h:29-96` (`secp521r1_schnorrsig_sign`) — FND-266628
- `p521/src/modules/schnorrsig/main_impl.h:127-209` (`secp521r1_adaptor_presign`) — FND-266628
- `p521/include/secp521r1_schnorrsig.h:16-45` (`secp521r1_schnorrsig_sign and secp521r1_adaptor_presign declarations`) — FND-266628
- `p521/src/test_verify.c:238-274` (`Roasbeef Schnorr and adaptor positive-only test block`) — FND-266628
- `p521/src/test_verify.c:783-1077` (`test_negative_and_boundary_apis`) — FND-266628
- `p521/src/ctime_tests.c:222-244` (`run_api_ctime_tests Schnorr and adaptor_presign positive-only calls`) — FND-266628
- `p521/src/ctime_tests.c:440-534` (`run_api_ctime_tests section 10 invalid-secret rejection paths`) — FND-266628
- `p521/src/tests_exhaustive_order_impl.h:200-210` (`ex_test_ecdsa_schnorr Schnorr signing loop`) — FND-266628
- `p521/src/tests_exhaustive_order_impl.h:348-364` (`exhaustive adaptor presigning loop`) — FND-266628

## Suggested fix for FND-262917

Add a paired known-answer test to `p521/src/test_verify.c` and `p521/tools/reference.py` using two canonical nonzero secret scalars whose bytewise XOR has 66 distinct nonzero bytes (for example `1` and `0x010203...4143`), fixing a distinct-byte auxiliary mask and asserting full 132-byte signature equality.

## Suggested fix for FND-266628

Add negative and boundary tests in `p521/src/test_verify.c` (and invalid-input checks in `p521/src/ctime_tests.c` and `p521/src/tests_exhaustive_order_impl.h`) covering invalid or zeroed `keypair` and `adaptor_point` inputs, the unbuilt static context, empty messages (`NULL, 0`), non-empty null-message rejection (`NULL, 1`), and sentinel-filled output zeroing on every return-`0` path.
