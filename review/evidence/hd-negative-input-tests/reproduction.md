# Reproduction — Add negative-input and output-zeroing tests for HD seckey and serialization APIs

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:275-286` (`secp521r1_hd_xpub_pubkey`) — FND-120340
- `p521/src/test_verify.c:186-206` (`test_roasbeef_vectors (only two secp521r1_hd_xpub_pubkey calls)`) — FND-120340
- `p521/include/secp521r1_hd.h:71-76` (`secp521r1_hd_xpub_pubkey declaration`) — FND-120340
- `p521/src/modules/hd/main_impl.h:288-326` (`secp521r1_hd_xpriv_serialize and secp521r1_hd_xpriv_parse`) — FND-120691
- `p521/src/test_verify.c:174-213` (`test_roasbeef_vectors (all hd_xpriv_serialize calls)`) — FND-120691
- `p521/fuzz/fuzz_p521.c:155-168` (`fuzz_p521.c HD parse/serialize round-trip`) — FND-120691
- `p521/src/modules/hd/main_impl.h:257-273` (`secp521r1_hd_xpriv_seckey`) — FND-122409
- `p521/src/test_verify.c:176-185` (`secp521r1_hd_xpriv_seckey sole test call`) — FND-122409
- `p521/src/modules/hd/main_impl.h:328-339` (`secp521r1_hd_xpub_serialize`) — FND-122435
- `p521/src/test_verify.c:186-218` (`secp521r1_hd_xpub_serialize unit test calls`) — FND-122435
- `p521/fuzz/fuzz_p521.c:163-167` (`fuzz_p521 case 4 secp521r1_hd_xpub_serialize call`) — FND-122435

## Suggested fix for FND-120340

Add a negative-test block in `p521/src/test_verify.c` that pre-fills `pubkey` with nonzero sentinel bytes, invokes `secp521r1_hd_xpub_pubkey` on an all-zero `xpub`, an `xpub` with `x = 2^521 - 1`, a non-curve `x`, nonzero reserved high bits, wrong prefix, and `NULL` `xpub`, and asserts return `0` and all-zero `pubkey.data` on each case.

## Suggested fix for FND-120691

Add a negative test in `p521/src/test_verify.c` that pre-fills `out146` with nonzero sentinel bytes, passes a zero-initialized `secp521r1_hd_xpriv` (and a bad-header/out-of-range-scalar `xpriv`) to `secp521r1_hd_xpriv_serialize`, and asserts return `0` and all-zero `out146`.

## Suggested fix for FND-122409

Add negative unit tests in `p521/src/test_verify.c` calling `secp521r1_hd_xpriv_seckey` with pre-filled `seckey66` on `d = 0`, `d = n`, `xpriv->data[80] = 0x02`, bad headers, and `NULL` arguments, asserting return `0` and all-zero `seckey66`.

## Suggested fix for FND-122435

Add negative unit tests in `p521/src/test_verify.c` calling `secp521r1_hd_xpub_serialize` with pre-filled `out146` on a zero-filled `xpub`, an `xpriv`-versioned struct, and a mutated 66-byte coordinate, asserting return `0` and all-zero `out146`.
