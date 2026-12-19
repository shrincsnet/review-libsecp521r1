# Reproduction — Fuzz adaptor preverify with an independent adaptor point

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/fuzz/fuzz_p521.c`

## Cited source locations

- `p521/fuzz/fuzz_p521.c:7-18` (`harness header listing Schnorr and Adaptor verify/preverify surfaces`) — FND-116107
- `p521/fuzz/fuzz_p521.c:123-134` (`case 2: one parse and adaptor_preverify with &pk, &pk`) — FND-116107
- `p521/include/secp521r1_schnorrsig.h:47-55` (`secp521r1_adaptor_preverify declaration with pubkey and adaptor_point parameters`) — FND-116107
- `p521/src/modules/schnorrsig/main_impl.h:211-249` (`secp521r1_adaptor_preverify`) — FND-116107
- `p521/src/test_verify.c:245-274` (`Roasbeef adaptor even and odd vectors with distinct P and T`) — FND-116107
- `p521/src/test_verify.c:432-459` (`MuSig2 case 5 adaptor preverify with separate agg_pk and adap_pk`) — FND-116107
- `p521/src/tests_exhaustive_order_impl.h:341-365` (`small-order adaptor loop with t_i = (a % (EXHAUSTIVE_TEST_ORDER - 1)) + 1`) — FND-116107
- `p521/README.md:16-20` (`stated validation scope including ASan/UBSan fuzzers and exhaustive orders 7, 17, 61`) — FND-116107
- `p521/README.md:79-84` (`make check-fuzz: standalone ASan/UBSan fuzzer across all 8 harnesses`) — FND-116107

## Suggested fix for FND-116107

Parse a second independent 66-byte point from additional input bytes and pass it as adaptor_point, for example requiring at least 66 + 66 + 132 bytes and moving the message offset to buf + 264.
