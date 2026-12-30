# Reproduction — Build both fuzzers against the 21x25 field backend in CI

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/Makefile`

## Cited source locations

- `p521/fuzz/fuzz_p521.c:59-70` (`LLVMFuzzerTestOneInput: input selector and dispatch entry`) — FND-179905
- `p521/src/curves/secp521r1_field_mul.h:5-83` (`SECP256K1_WIDEMUL_INT64 21x25 field mul/sqr kernels`) — FND-179905
- `src/util.h:315-344` (`wide-multiply backend selector: INT128_STRUCT, INT128_NATIVE, INT64 and auto branches`) — FND-179905

## Suggested fix for FND-179905

Pass `CFLAGS="-O2 -DUSE_FORCE_WIDEMUL_INT64"` (and optionally `-DVERIFY`) to the `check-fuzz` and `fuzz-libfuzzer` steps, so both fuzzers build and run the 21x25 backend as well.
