# Reproduction — Test ecmult_gen blinding behavior and guard context rebuilds

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/tools/reference.py`

## Cited source locations

- `p521/src/ecmult_gen_impl.h:116-173` (`p521_ecmult_gen_blind`) — FND-121768
- `p521/src/p521_impl.h:751-758` (`secp521r1_context_randomize`) — FND-121768
- `p521/src/test_verify.c:1079-1092` (`main single secp521r1_context_randomize call`) — FND-121768
- `p521/src/ecmult_gen_impl.h:116-156` (`p521_ecmult_gen_blind raw unframed p521/gen_blind/1 SHAKE256 transcript (114B -> 132B)`) — FND-154701
- `p521/src/test_verify.c:1085-1089` (`Sole secp521r1_context_randomize call in test_verify.c (checks == 1 only)`) — FND-154701
- `p521/tools/reference.py:1-40` (`Reference model contains zero definitions or vectors for p521/gen_blind/1`) — FND-154701
- `p521/src/ecmult_gen.h:13-24` (`p521_ecmult_gen_context (scalar_offset, ge_offset, proj_blind)`) — FND-177550
- `p521/src/ecmult_gen_impl.h:47-112` (`p521_ecmult_gen: scalar_offset add (L61), ge_offset add (L106), no invariant check`) — FND-177550
- `p521/src/ecmult_gen_impl.h:116-173` (`p521_ecmult_gen_blind: installs ge_offset and scalar_offset`) — FND-177550
- `p521/src/modules/schnorrsig/main_impl.h:72-82` (`schnorr sign closing self-verification and zeroing on failure`) — FND-177550
- `p521/src/modules/schnorrsig/main_impl.h:184-193` (`adaptor presign closing preverify and zeroing on failure`) — FND-177550
- `p521/src/tests.c:648-661` (`main: runs run_field_tests, run_scalar_tests, run_group_tests only`) — FND-177550
- `p521/src/ctime_tests.c:164-169` (`run_api_ctime_tests: context_randomize on healthy context`) — FND-177550
- `p521/src/tests_exhaustive.c:171-185` (`main: healthy CONTEXT_NONE context; ecmult_gen called without mutation`) — FND-177550
- `p521/fuzz/fuzz_p521.c:49-55` (`fuzz_init: creates SECP521R1_CONTEXT_NONE context`) — FND-177550
- `p521/src/p521_impl.h:89-118` (`p521_selftest_passes: memcmp, SHA-512, SHAKE256 and G on-curve only`) — FND-177550
- `p521/src/ecmult_gen_impl.h:17-24` (`the build, which sets the flag without testing it, and the accessor that reads it`) — FND-145407
- `p521/src/ecmult_gen_impl.h:26-31` (`the clear routine, which zeroes the flag and the three blinding fields`) — FND-145407
- `p521/src/p521_impl.h:165-171` (`the only caller of the build, the preallocated creation entry`) — FND-145407
- `p521/src/p521_impl.h:751-758` (`randomisation, which tests the flag and calls the blinding routine, not the build`) — FND-145407
- `p521/src/p521_impl.h:187-193` (`preallocated cloning, which assigns the whole context by value`) — FND-145407
- `p521/src/modules/hd/main_impl.h:115-115` (`one of the eight module entry points that gate on the flag`) — FND-145407

## Suggested fix for FND-121768

Add a test in `p521/src/test_verify.c` computing `secp521r1_ec_pubkey_create` and `secp521r1_schnorrsig_sign` for `sk = 1` and `sk = n - 1` before randomization, after seed 1, after chained seed 2, and after `secp521r1_context_randomize(ctx, NULL)`, asserting byte-identical outputs across all four states.

## Suggested fix for FND-154701

Add a deterministic unit test in `p521/src/tests.c` or `test_verify.c` (and a matching helper in `reference.py`) pinning `proj_blind` and `scalar_offset` after `p521_ecmult_gen_blind(ctx, seed32)` against an independent `hashlib.shake_256` oracle.

## Suggested fix for FND-177550

Add one test that perturbs one half of the offset pair, calls Schnorr signing and adaptor pre-signing, and asserts a zero return with an all-zero output.

## Suggested fix for FND-145407

An assertion in the build, and a line in the public header.
