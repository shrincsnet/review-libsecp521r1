# Reproduction — Add missing negative tests for pubkey parsing and Silent Payments failure paths

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/eckey_impl.h:23-80` (`p521_eckey_pubkey_parse_packed and p521_eckey_pubkey_parse`) — FND-384656
- `p521/src/p521_impl.h:278-290` (`secp521r1_ec_pubkey_parse`) — FND-384656
- `p521/src/field_impl.h:145-187` (`p521_fe_is_zero, p521_fe_set_bytes_mod, p521_fe_set_bytes_limit`) — FND-384656
- `p521/src/field_9x58_impl.h:262-272` (`p521_fe_impl_set_bytes_limit (9x58)`) — FND-384656
- `p521/src/field_21x25_impl.h:191-198` (`p521_fe_impl_set_bytes_limit (21x25)`) — FND-384656
- `p521/src/test_verify.c:118-143` (`test_wycheproof_ecdh public parse loop`) — FND-384656
- `p521/src/test_verify.c:853-876` (`test_negative_and_boundary_apis malformed packed66/SEC1/hybrid checks`) — FND-384656
- `p521/src/tests.c:101-125` (`run_field_tests set_bytes_limit boundary checks`) — FND-384656
- `p521/src/tests.c:515-520` (`run_group_tests 132-byte ge_from_bytes x = p check`) — FND-384656
- `p521/fuzz/fuzz_p521.c:71-93` (`LLVMFuzzerTestOneInput case 0 pubkey parse round-trip`) — FND-384656
- `p521/tools/reference.py:109-161` (`decode_packed and decode_sec1 (decode_sec1 unused)`) — FND-384656
- `p521/README.md:28-41` (`canonical packed66/SEC1 encoding requirements`) — FND-384656
- `p521/src/modules/silentpayments/main_impl.h:536-590` (`secp521r1_silentpayments_recipient_scan_outputs: n_found_outputs=0 and found_outputs clearing before`) — FND-384622
- `p521/src/modules/silentpayments/main_impl.h:169-199` (`secp521r1_silentpayments_sender_create_outputs argument/zeroing block`) — FND-384622
- `p521/src/test_verify.c:569-601` (`test_silentpayments tampered prevouts_summary and sender error block`) — FND-384622
- `p521/src/tests_exhaustive_order_impl.h:242-366` (`ex_test_modules (ECDH/extrakeys, MuSig2, adaptor only)`) — FND-384622
- `p521/src/tests_exhaustive.c:17-24` (`module defines of the full-order exhaustive binary`) — FND-384622
- `p521/src/tests.c:648-661` (`main: run_field_tests, run_scalar_tests, run_group_tests`) — FND-384622
- `p521/include/secp521r1_silentpayments.h:196-231` (`recipient_scan_outputs contract: found_outputs zeroed on failure, n_found_outputs out`) — FND-384622
- `p521/include/secp521r1_silentpayments.h:46-78` (`sender_create_outputs contract: generated_outputs zeroed on error`) — FND-384622
- `p521/src/ctime_tests.c:440-534` (`invalid-secret rejection paths (ret checked, outputs never read back)`) — FND-384622

## Suggested fix for FND-384656

Add negative cases to `p521/src/test_verify.c` (lines 853-875) that pass 67-byte `0x02`/`0x03` and 133-byte `0x04`/`0x06`/`0x07` inputs with `x = p`, `x = 2^521`, and `y = p`, and assert that `secp521r1_ec_pubkey_parse` returns 0. Also extend the Python `decode_sec1` self-check.

## Suggested fix for FND-384622

Six assertions in the existing `test_silentpayments`. After the five tampered-summary calls, check `n_found == 0` and `memcmp` both `found_output` structs against zero. After the invalid-seckey sender call, check both generated pubkeys are all-zero. A silent-payments section in `ex_test_modules` would carry the same checks to the small-order suites.
