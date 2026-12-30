# Reproduction — Add known-answer tests for long Schnorr messages and RFC 6979 nonce options

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/p521_impl.h:844-854` (`p521_schnorr_challenge`) — FND-164644
- `p521/src/shake256_impl.h:122-141` (`p521_shake256_v4_write_frame and p521_shake256_v4_init`) — FND-164644
- `p521/src/test_verify.c:223-274` (`3b known-answer Schnorr and adaptor vectors with 7-byte messages`) — FND-164644
- `p521/src/test_verify.c:289-369` (`3c MuSig2 known-answer transcripts with 7-byte and 32-byte messages`) — FND-164644
- `p521/src/test_verify.c:885-893` (`tagged_shake256 return-value-only checks`) — FND-164644
- `p521/src/ctime_tests.c:222-234` (`ctime schnorrsig_sign and verify with a 32-byte message`) — FND-164644
- `p521/src/tests_exhaustive_order_impl.h:193-209` (`ex_test_ecdsa_schnorr exhaustive Schnorr loop with a 32-byte message`) — FND-164644
- `p521/fuzz/fuzz_p521.c:123-133` (`fuzz case 2 Schnorr verify and adaptor preverify without expected output`) — FND-164644
- `p521/src/p521_impl.h:474-570` (`p521_nonce_function_rfc6979 and secp521r1_ecdsa_sign_inner`) — FND-245064
- `p521/src/sha512_impl.h:184-242` (`p521_rfc6979_hmac_sha512_initialize and p521_rfc6979_hmac_sha512_generate`) — FND-245064
- `p521/include/secp521r1.h:99-107` (`secp521r1_nonce_function typedef`) — FND-245064
- `p521/include/secp521r1.h:258-274` (`secp521r1_nonce_function_rfc6979/default exports and secp521r1_ecdsa_sign ndata comment`) — FND-245064
- `p521/src/test_verify.c:709-880` (`test_verify ECDSA signing call sites (all pass NULL noncefp and NULL noncedata)`) — FND-245064
- `p521/src/ctime_tests.c:200-211` (`run_api_ctime_tests valid-key ECDSA signing calls (NULL noncefp and noncedata)`) — FND-245064
- `p521/src/ctime_tests.c:491-504` (`run_api_ctime_tests bad-key ECDSA signing calls (NULL noncefp and noncedata)`) — FND-245064

## Suggested fix for FND-164644

Add a known-answer case in `p521/src/test_verify.c` with a message of 50 bytes (and a neighbouring 49-byte case) whose signature or challenge digest is computed independently of the library.

## Suggested fix for FND-245064

Port the upstream secp256k1 nonce-generator and DRBG retry tests to `p521/src/test_verify.c` (covering all four null/non-null extra-data and algorithm-label combinations, distinct algorithm labels, and consecutive retry draws) and document the parameter lengths and retry rules in `p521/include/secp521r1.h`.
