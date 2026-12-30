# Reproduction — Add HD boundary tests for seed length, depth overflow, scalar range and depth-0 metadata

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:47-79` (`secp521r1_hd_master`) — FND-156026
- `p521/src/test_verify.c:174-184` (`only seedlen == 64 call in test_verify.c`) — FND-156026
- `p521/src/ctime_tests.c:289-297` (`only seedlen == 64 call in ctime_tests.c`) — FND-156026
- `p521/src/modules/hd/main_impl.h:139-255` (`secp521r1_hd_derive_priv and secp521r1_hd_derive_pub`) — FND-156027
- `p521/src/test_verify.c:194-220` (`existing HD derivation tests (depth 0/1 only)`) — FND-156027
- `p521/src/modules/hd/main_impl.h:306-326` (`secp521r1_hd_xpriv_parse: memset output at L312, memcpy input to tmp at L314`) — FND-184886
- `p521/src/modules/hd/main_impl.h:11-21` (`146-byte layout: scalar66 at [80..145]`) — FND-184886
- `p521/src/scalar_impl.h:226-231` (`p521_scalar_set_b66_seckey: rejects overflow and zero`) — FND-184886
- `p521/src/test_verify.c:168-184` (`sole unit-test parse call at L179 on separate parsed_priv and out146 (master vector only)`) — FND-184886
- `p521/fuzz/fuzz_p521.c:153-163` (`fuzz parse call at L159 on separate xp and buf`) — FND-184886
- `p521/src/modules/hd/main_impl.h:81-106` (`p521_hd_validate_xpriv and p521_hd_validate_xpub`) — FND-281856
- `p521/src/modules/hd/main_impl.h:108-209` (`secp521r1_hd_xpub_from_xpriv and secp521r1_hd_derive_priv`) — FND-281856
- `p521/include/secp521r1_hd.h:78-100` (`secp521r1_hd_xpriv_parse and secp521r1_hd_xpub_parse canonical 146-byte contract`) — FND-281856
- `p521/src/test_verify.c:168-221` (`test_roasbeef_vectors section 3a (sole deterministic HD unit test block)`) — FND-281856
- `p521/src/ctime_tests.c:287-307` (`HD constant-time check block`) — FND-281856
- `p521/fuzz/fuzz_p521.c:153-169` (`LLVMFuzzerTestOneInput selector 4 (HD parse/serialize round-trip)`) — FND-281856
- `p521/vectors/roasbeef_packed66/hd.txt:5-18` (`master, hardened, and normal 146-byte extended key vectors`) — FND-281856

## Suggested fix for FND-156026

Add boundary assertions in `p521/src/test_verify.c` verifying `secp521r1_hd_master` rejects `seedlen = 0, 31, 65` and accepts `seedlen = 32, 64`.

## Suggested fix for FND-156027

Add depth-`255` rejection assertions for both `secp521r1_hd_derive_priv` and `secp521r1_hd_derive_pub` in `p521/src/test_verify.c`.

## Suggested fix for FND-184886

Add a test with one 246-byte buffer: place a valid xpriv at offset 0 and call parse with output
at offset 100. Expect 0 for 2^368 - 1; 1 with scalar 2^368 for 2^368; and 1 with scalar 2^368
for 2^368 + 1, where only the last input changes value.

## Suggested fix for FND-281856

Add deterministic tests in `p521/src/test_verify.c` for both `secp521r1_hd_xpriv_parse` and `secp521r1_hd_xpub_parse`: assert return 0 with zeroed output when depth 0 carries nonzero `data[8..11]` or `data[12..15]`, and assert return 1 plus matching neutering and child derivation when depth 1 carries all-zero `data[8..15]`.
