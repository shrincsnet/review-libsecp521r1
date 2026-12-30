# Reproduction — Add negative tests for adaptor signatures, adapt boundary secrets and failure clearing

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/test_verify.c:238-273` — FND-297289
- `p521/vectors/roasbeef_packed66/adaptor.txt:4-8` — FND-297289
- `p521/include/secp521r1_schnorrsig.h:27-34` — FND-297289
- `p521/src/modules/schnorrsig/main_impl.h:98-125` — FND-297289
- `p521/src/eckey_impl.h:23-39` — FND-297289
- `p521/README.md:22-37` — FND-297289
- `p521/src/test_verify.c:1050-1073` (`adapt boundary tests (z + t == 0, presig overflow, t == 0)`) — FND-126695
- `p521/src/test_verify.c:784-799` (`bad_keys: 0, n, n + 1, 2^521, 2^528 - 1`) — FND-126695
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`secp521r1_adaptor_adapt`) — FND-126695
- `p521/src/test_verify.c:1051-1073` (`the adaptor completion negative block: zpresig zeroed at L1053, its second half rewritten at L1054/L`) — FND-334532
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`secp521r1_adaptor_adapt (the copy at L266, the s half at L267, the 132-byte wipe at L268)`) — FND-334532
- `src/util.h:221-235` (`secp256k1_memczero (the helper the wipe calls, shared with the library the port was taken from)`) — FND-334532
- `p521/fuzz/fuzz_p521.c:1-315` (`the standalone fuzzer's eight harnesses, none of which calls secp521r1_adaptor_adapt`) — FND-334532

## Suggested fix for FND-297289

In the adaptor even and odd blocks, add negative checks that copy the completed signature, replace bytes 66 to 131 with n - s and require verification to return 0, then restore it, flip bit 7 of byte 0 and require verification to return 0, covering both directions.

## Suggested fix for FND-126695

Say that t ≥ n is untested, and add a test passing n and 66 bytes of 0xff as the secret.

## Suggested fix for FND-334532

Give the pre-signature a non-zero first 66 bytes before line 1064, for instance by filling
it with 0x5a. The comparisons then test the length that is cleared instead of the contents
that were copied. The implementation needs no change.
