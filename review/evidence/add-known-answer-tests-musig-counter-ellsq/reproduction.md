# Reproduction — Add fixed-byte tests for MuSig2 counter nonces and ElligatorSquared ECDH hashes

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/test_verify.c:424-458` (`counter-mode adaptor round-trip`) — FND-125894
- `p521/src/test_verify.c:1042-1046` (`counter-mode rejected NULL message`) — FND-125894
- `p521/src/test_verify.c:297-418` (`Roasbeef pubnonce and partial-signature comparisons`) — FND-125894
- `p521/src/ctime_tests.c:343-359` (`counter-mode secret-memory check`) — FND-125894
- `p521/src/testdata/roasbeef_vectors.h:1-6` (`generated Roasbeef vector header`) — FND-125894
- `p521/src/test_verify.c:620-676` (`test_ellsq xdh checks`) — FND-126047
- `p521/src/ctime_tests.c:410-519` (`ellsq xdh constant-time calls and invalid-secret return check`) — FND-126047
- `p521/fuzz/fuzz_p521.c:259-278` (`fuzz default branch, ellsq decode and encode only`) — FND-126047
- `p521/src/shake256.h:25-32` (`libp521/v4 D(L, tag, ...) framing comment`) — FND-126047
- `p521/src/shake256_impl.h:122-147` (`p521_shake256_v4_write_frame, p521_shake256_v4_init, p521_shake256_v4_finish`) — FND-126047
- `p521/tools/reference.py:166-179` (`derive, the independent D() helper, with no ellsq/bip324 caller`) — FND-126047

## Suggested fix for FND-125894

Compare the serialized pubnonce for two counters, with the extra input present and absent, to bytes from an independent implementation of the documented framing.

## Suggested fix for FND-126047

Pass fixed ell_a132, ell_b132, and x66 into each hash function, including a null prefix, and compare the 32 bytes with SHAKE256 computed outside this library. Also require that swapping the two encodings changes the digest.
