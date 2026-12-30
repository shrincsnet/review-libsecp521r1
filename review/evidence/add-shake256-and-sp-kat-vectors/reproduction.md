# Reproduction — Add independent known-answer vectors for SHAKE256 padding and Silent Payments tags

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/shake256_impl.h:14-141` (`P521_SHAKE256_RATE, p521_shake256_write, p521_shake256_finalize, p521_shake256_v4_init`) — FND-247902
- `p521/src/p521_impl.h:89-118` (`p521_selftest_passes`) — FND-247902
- `p521/src/test_verify.c:163-462` (`test_roasbeef_vectors`) — FND-247902
- `p521/src/test_verify.c:887-1055` (`tagged_shake256 and MuSig2 negative-path tests`) — FND-247902
- `p521/src/ctime_tests.c:222-355` (`Constant-time Schnorr, adaptor, HD, and MuSig2 checks`) — FND-247902
- `p521/src/tests_exhaustive_order_impl.h:191-365` (`ex_test_ecdsa_schnorr and exhaustive adaptor/MuSig loops`) — FND-247902
- `p521/fuzz/fuzz_p521.c:123-203` (`LLVMFuzzerTestOneInput cases 2 and 5`) — FND-247902
- `p521/src/shake256.h:12-32` (`p521_shake256 struct and v4_init/v4_finish declarations`) — FND-242114
- `p521/src/shake256_impl.h:131-147` (`p521_shake256_v4_init and p521_shake256_v4_finish`) — FND-242114
- `p521/src/modules/silentpayments/main_impl.h:50-66` (`p521_sp_calculate_input_hash_scalar`) — FND-242114
- `p521/src/modules/silentpayments/main_impl.h:90-110` (`p521_sp_create_output_tweak`) — FND-242114
- `p521/src/modules/silentpayments/main_impl.h:341-377` (`secp521r1_silentpayments_recipient_label_create`) — FND-242114
- `p521/doc/silentpayments.md:7-15` (`Domain-Separated Hashes specification`) — FND-242114
- `p521/src/test_verify.c:478-618` (`test_silentpayments`) — FND-242114
- `p521/src/tests.c:648-662` (`main (field, scalar, and group tests only)`) — FND-242114
- `p521/src/testdata/roasbeef_vectors.h:1-20` (`Roasbeef packed66 vector table (HD, Schnorr, Adaptor, MuSig2 only)`) — FND-242114

## Suggested fix for FND-247902

Add a known-answer check in `p521/src/test_verify.c` calling `secp521r1_tagged_shake256` with a 1-byte tag and 76-byte message (135 absorbed bytes) or `secp521r1_schnorrsig_verify` with a 48-byte message (271 absorbed bytes) against an independent FIPS 202 SHAKE256 oracle.

## Suggested fix for FND-242114

Add independently computed known-answer vectors to `test_silentpayments` in `p521/src/test_verify.c` checking exact bytes for the `sp/label` tweak and serialized label, the `sp/inputs` scalar in `prevouts_summary`, and the generated unlabeled and labeled output public keys (`out0`, `out1`).
