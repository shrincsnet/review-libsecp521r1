# Reproduction — Pin multi-block SHAKE256 and ElligatorSquared ECDH outputs against reference vectors

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/test_verify.c:887-894` (`Sole secp521r1_tagged_shake256 test calls (outlen 0 and 16, return-value only)`) — FND-154255
- `p521/src/p521_impl.h:787-798` (`secp521r1_tagged_shake256 public arbitrary-length XOF entry point`) — FND-154255
- `p521/src/shake256_impl.h:95-148` (`p521_shake256_squeeze 136-byte rate loop and p521_shake256_v4_finish`) — FND-154255
- `p521/src/test_verify.c:620-676` (`test_ellsq xdh calls: bip324, NULL default, prefix, NULL prefix`) — FND-170009
- `p521/src/test_verify.c:110-142` (`ecdh_raw_x66_cb and Wycheproof raw shared-X comparison`) — FND-170009
- `p521/src/ctime_tests.c:410-438` (`ellsq xdh constant-time calls and return checks`) — FND-170009
- `p521/fuzz/fuzz_p521.c:259-278` (`fuzz branch calls ellsq decode/encode only`) — FND-170009

## Suggested fix for FND-154255

Add a deterministic test in `p521/src/test_verify.c` calling `secp521r1_tagged_shake256` with `outlen >= 137` (for example 200 bytes) and comparing all output bytes against an independent `hashlib.shake_256` reference vector.

## Suggested fix for FND-170009

Pass a test callback that copies `x66` into a buffer and compare it with an independently derived shared X, for example from fixed secret keys in a small reference script, or with a fixed vector, as the plain ECDH test does with `ecdh_raw_x66_cb` and `p521_wp_ecdh_shareds`.
