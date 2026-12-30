# Reproduction — Add field byte-parsing boundary tests and stop stale buffers hiding zero-output failures

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`

## Cited source locations

- `p521/src/testdata/secp521r1.h:9-16` (`p521_fe_vecs[0..6] (line 15 is 2^520 - 1, not 2^512 - 1)`) — FND-121568
- `p521/src/field_9x58_impl.h:244-285` (`p521_bytes_to_words and p521_fe_impl_get_bytes`) — FND-121568
- `p521/src/tests.c:101-134` (`run_field_tests deterministic boundary checks`) — FND-121568
- `p521/src/tests.c:101-125` (`run_field_tests`) — FND-256746
- `p521/src/field_9x58_impl.h:262-272` (`p521_fe_impl_set_bytes_limit`) — FND-256746
- `p521/src/field_21x25_impl.h:191-198` (`p521_fe_impl_set_bytes_limit`) — FND-256746
- `p521/src/ctime_tests.c:73-90` (`run_field_scalar_group_ctime_tests`) — FND-256746
- `p521/src/test_verify.c:118-142` (`test_wycheproof_ecdh`) — FND-256746
- `p521/src/eckey_impl.h:23-80` (`p521_eckey_pubkey_parse_packed, p521_eckey_pubkey_parse`) — FND-256746
- `p521/fuzz/fuzz_p521.c:71-93` (`LLVMFuzzerTestOneInput`) — FND-256746
- `src/crypto/p521.cpp:318-332` (`FeFromBytes`) — FND-256746
- `p521/src/tests.c:44-99` (`run_field_tests p521_fe_vecs loop`) — FND-121139
- `p521/src/testdata/secp521r1.h:5-11` (`p521_fe_vecs[0]`) — FND-121139

## Suggested fix for FND-121568

Add deterministic checks in `p521/src/tests.c` (lines 101-134) loading `2^512 - 1` (`0x00, 0x00, 0xff^64`) and `2^512` (`0x00, 0x01, 0x00^64`) via `p521_fe_set_bytes_limit`, asserting exact `p521_fe_get_bytes` round-trips and verifying `(2^512 - 1) + 1 == 2^512`.

## Suggested fix for FND-256746

In run_field_tests (p521/src/tests.c, lines 101-125), loop over each single bit 1 to 7 of byte 0 (0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80) on both all-zero and p minus 1 tails, asserting p521_fe_set_bytes_limit returns 0 on both backends. No production parser code needs to change.

## Suggested fix for FND-121139

Add `memset(buf, 0xaa, sizeof(buf));` before each `p521_fe_get_bytes(buf, ...)` call (and set `c` to a non-zero element before `p521_fe_mul`, `p521_fe_sqr`, and `p521_fe_inv`) in `p521/src/tests.c` lines 51-92 so zero outputs must actively overwrite non-zero bytes.
