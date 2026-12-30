# Reproduction — Close negative-test gaps in tweak, recovery, keypair and MuSig2 tests

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/test_verify.c:782-838` (`test_negative_and_boundary_apis`) — FND-115972
- `p521/src/p521_impl.h:710-749` (`secp521r1_ec_seckey_tweak_mul and secp521r1_ec_pubkey_tweak_mul`) — FND-115972
- `p521/src/ctime_tests.c:182-197` (`run_api_ctime_tests seckey tweak section`) — FND-115972
- `p521/src/tests_exhaustive_order_impl.h:283-290` (`exhaustive pubkey_tweak_mul check`) — FND-115972
- `p521/src/test_verify.c:709-714` (`test_recovery_and_callbacks: valid recoverable round-trip`) — FND-124509
- `p521/src/test_verify.c:770-771` (`test_recovery_and_callbacks: recid = 4 illegal-argument case`) — FND-124509
- `p521/fuzz/fuzz_p521.c:141` (`fuzz_p521: recoverable parse branch`) — FND-124509
- `p521/src/tests_exhaustive_order_impl.h:223-233` (`exhaustive recovery block (no parse_compact call)`) — FND-124509
- `p521/src/p521_impl.h:389-408` (`secp521r1_ecdsa_signature_parse_compact (related gap)`) — FND-124509
- `p521/UPSTREAM.md:74-84` (`upstream file mapping for the recovery module`) — FND-124509
- `p521/src/test_verify.c:753-777` (`test_recovery_and_callbacks`) — FND-113317
- `p521/src/p521_impl.h:292-326` (`secp521r1_ec_pubkey_serialize`) — FND-113317
- `p521/src/p521_impl.h:262-272` (`secp521r1_pubkey_load`) — FND-113317
- `p521/src/modules/extrakeys/main_impl.h:64-71` (`secp521r1_keypair_sec`) — FND-113317
- `p521/src/p521_impl.h:40-45` (`ARG_CHECK`) — FND-113317
- `p521/src/test_verify.c:900-1045` (`the MuSig2 negative tests: 13 calls expecting 0, every one varying the session or the cache`) — FND-125964
- `p521/src/tests_exhaustive_order_impl.h:314-330` (`the exhaustive MuSig2 loop: snA with kpa, snB with kpb, both expecting 1`) — FND-125964

## Suggested fix for FND-115972

After line 827, loop over `bad_keys[1]` to `bad_keys[4]` and check that `secp521r1_ec_seckey_tweak_mul` and `secp521r1_ec_pubkey_tweak_mul` both return 0, restoring the working key and public key between calls as lines 829-830 already do.

## Suggested fix for FND-124509

Port the upstream negative case into `test_recovery_and_callbacks`: fill `rsig2` with a non-zero pattern, call the parser with `r = n`, then `s = n`, and assert return 0, an unchanged illegal-callback counter, and 133 zero bytes.

## Suggested fix for FND-113317

Fill out66 with 0x55 again directly before the call at line 772, or use a separate buffer with a nonzero fill for this one check. A mutation check (delete line 67 of the extrakeys module, rebuild, and expect test_verify to fail) would confirm the repair.

## Suggested fix for FND-125964

One call that signs with a nonce generated for the other signer's key and expects 0, placed beside
the existing negative cases, would cover the comparison.
