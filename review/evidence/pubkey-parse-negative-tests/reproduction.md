# Reproduction — Add negative and encoding tests for public key parsing

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`
- `p521/tools/reference.py`

## Cited source locations

- `p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed`) — FND-132734
- `p521/src/p521_impl.h:278-290` (`secp521r1_ec_pubkey_parse`) — FND-132734
- `p521/src/field_impl.h:145-187` (`p521_fe_is_zero, p521_fe_set_bytes_mod, p521_fe_set_bytes_limit`) — FND-132734
- `p521/src/test_verify.c:853-862` (`test_negative_and_boundary_apis packed66 reserved-bit loop`) — FND-132734
- `p521/src/tests.c:101-125` (`run_field_tests set_bytes_limit boundary checks`) — FND-132734
- `p521/src/tests.c:515-520` (`run_group_tests 132-byte ge_from_bytes x = p check`) — FND-132734
- `p521/src/tests_exhaustive.c:296-305` (`x = 0 packed66 parse and p521_fe_is_zero check`) — FND-132734
- `p521/fuzz/fuzz_p521.c:71-93` (`LLVMFuzzerTestOneInput case 0 pubkey parse round-trip`) — FND-132734
- `p521/tools/reference.py:377-381` (`check_all decode_packed self-check`) — FND-132734
- `p521/README.md:22-37` (`packed66 canonical format specification`) — FND-132734
- `p521/src/eckey_impl.h:23-38` (`p521_eckey_pubkey_parse_packed: reserved-bit mask at L29 before parity and x extraction`) — FND-176954
- `p521/src/test_verify.c:801-806` (`base key for the packed66 negative loop: set_small_be66(sk, 0x12345U); ec_pubkey_create`) — FND-176954
- `p521/src/test_verify.c:853-862` (`packed66 reserved-bit negative loop: OR one bit i in 1..6 into ser66[0] (0x01 base) and require pars`) — FND-176954
- `p521/fuzz/fuzz_p521.c:71-92` (`fuzz case 0: byte-exact packed66 uniqueness only when len == 66`) — FND-176954
- `p521/fuzz/fuzz_p521.c:286-310` (`standalone deterministic runner: 4000 xorshift64 inputs, buf[0] = iter & 7`) — FND-176954
- `p521/src/tests_exhaustive.c:298-305` (`the only other p521_eckey_pubkey_parse_packed call: positive x = 0`) — FND-176954
- `p521/src/eckey_impl.h:23-80` (`p521_eckey_pubkey_parse_packed and p521_eckey_pubkey_parse`) — FND-237715
- `p521/src/test_verify.c:853-876` (`test_negative_and_boundary_apis malformed packed66 and SEC1 checks`) — FND-237715
- `p521/src/test_verify.c:74-143` (`test_wycheproof_ecdsa and test_wycheproof_ecdh pubkey parse calls`) — FND-237715
- `p521/fuzz/fuzz_p521.c:71-93` (`LLVMFuzzerTestOneInput case 0 pubkey parse`) — FND-237715
- `p521/tools/reference.py:109-160` (`decode_packed and unused decode_sec1`) — FND-237715
- `p521/src/eckey_impl.h:55-104` (`p521_eckey_pubkey_parse (133-byte branch at L64-76) and p521_eckey_pubkey_serialize (uncompressed br`) — FND-125609
- `p521/include/secp521r1.h:124-130` (`serialization flags; SECP521R1_EC_UNCOMPRESSED is 0x04 || x || y`) — FND-125609
- `p521/src/test_verify.c:863-876` (`serializes the 133-byte form, then overwrites its first byte`) — FND-125609
- `p521/fuzz/fuzz_p521.c:74-91` (`round trips in the fuzz harness; byte comparison for the 66-byte form only`) — FND-125609
- `p521/fuzz/fuzz_p521.c:71-93` (`LLVMFuzzerTestOneInput (case 0 pubkey parse)`) — FND-119912
- `p521/fuzz/fuzz_p521.c:284-315` (`main (FUZZ_STANDALONE 4000-iteration runner)`) — FND-119912
- `p521/src/eckey_impl.h:55-80` (`p521_eckey_pubkey_parse`) — FND-119912
- `p521/src/test_verify.c:853-876` (`test_negative_and_boundary_apis (packed66/SEC1 checks)`) — FND-119912
- `p521/src/tests.c:101-125` (`p521_fe_set_bytes_limit boundary unit checks`) — FND-119912

## Suggested fix for FND-132734

Add deterministic negative tests in `p521/src/test_verify.c` (lines 853-862) and `p521/tools/reference.py` (`check_all`, lines 377-381) passing `0x01 || 0xff^65` and `0x81 || 0xff^65` to `secp521r1_ec_pubkey_parse` (length 66) and `decode_packed`, asserting rejection.

## Suggested fix for FND-176954

Add negative rows for the `0x00` and `0x80` bases and multi-bit rows such as `0x7e` and `0xfe`, each requiring the 66-byte parse to return 0.

## Suggested fix for FND-237715

Add deterministic negative cases in `p521/src/test_verify.c` lines 853-876 asserting `secp521r1_ec_pubkey_parse == 0` for cross-length prefix aliases at lengths 66, 67, and 133, for 132-byte and 134-byte SEC1 buffers, and for 65-byte and 68-byte buffers carrying valid prefixes.

## Suggested fix for FND-125609

Compare one serialized 133-byte key, for example the generator, with its fixed encoding, or at least check that the first byte is `0x04` before parsing it back.

## Suggested fix for FND-119912

Add deterministic negative tests in `p521/src/test_verify.c` flipping each bit `1..7` of `ser67[1]`, `ser133[1]`, and `ser133[67]` (asserting `secp521r1_ec_pubkey_parse == 0`), and seed `fuzz_p521.c` (both standalone and libFuzzer) with valid and near-boundary 66-byte, 67-byte, and 133-byte inputs.
