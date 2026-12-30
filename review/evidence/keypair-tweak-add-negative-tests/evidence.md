# Recorded evidence — Test keypair_tweak_add with zero, out-of-range and negating tweaks

Question: Should secp521r1_keypair_tweak_add get the same zero, tweak >= n and tweak == -sk tests as seckey_tweak_add and pubkey_tweak_add?

## FND-119909 — No test passes zero66 or tweak >= n to secp521r1_keypair_tweak_add or checks keypair zeroing on failure

- Severity: **informational** · Reviews: 3
- Full record: [FND-119909](https://shrincs.review/findings/FND-119909/)

In rbitcoin-org/libsecp521r1, test_verify.c checks zero, n, and -sk tweaks on seckey_tweak_add and pubkey_tweak_add, but no test anywhere passes zero66 or tweak >= n to secp521r1_keypair_tweak_add, no P-521-order test passes tweak == -sk, and no test checks keypair zeroing on failure.

### What is happening

This finding is about a test-coverage gap in `rbitcoin-org/libsecp521r1`. Although `secp521r1_keypair_tweak_add` in `p521/src/modules/extrakeys/main_impl.h` lines 82-127 currently handles all three boundary tweaks correctly and scrubs the keypair on failure, no test in the repository passes a zero tweak or a tweak at or above `n` to `secp521r1_keypair_tweak_add`, no P-521-order test passes a negating tweak (`-sk`), and no test verifies that `keypair->data` is zeroed after failure.

### Why it matters

Yes as a regression-coverage gap. `secp521r1_keypair_tweak_add` has its own constant-time dummy-scalar replacement (`p521_scalar_cmov` at line 103) and conditional output zeroing (`secp256k1_memczero` at line 110) separate from `secp521r1_ec_seckey_tweak_add`. Without boundary assertions, a regression that breaks failure zeroing or mishandles `tweak >= n` would pass the entire test suite.
