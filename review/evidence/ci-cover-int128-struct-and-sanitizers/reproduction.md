# Reproduction — Add CI lanes that compile the INT128_STRUCT field kernel with frame limits and sanitizers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/ci/ci.sh`

## Cited source locations

- `p521/README.md:103-113` (`README stack table and frame-gate footnote`) — FND-184003
- `p521/src/curves/secp521r1_field_mul.h:156-335` (`SECP256K1_INT128_STRUCT 9x58 field mul/sqr kernels`) — FND-184003
- `src/util.h:315-344` (`wide-multiply backend selector`) — FND-184003
- `p521/src/ecmult_impl.h:27-33` (`P521_WINDOW_A default and range`) — FND-184003
- `p521/src/curves/secp521r1_field_mul.h:5-83` (`SECP256K1_WIDEMUL_INT64 21x25 field mul/sqr kernels`) — FND-173362
- `p521/src/curves/secp521r1_field_mul.h:88-155` (`SECP256K1_INT128_NATIVE 9x58 field mul/sqr kernels`) — FND-173362
- `p521/src/curves/secp521r1_field_mul.h:156-335` (`SECP256K1_INT128_STRUCT 9x58 field mul/sqr kernels`) — FND-173362
- `src/util.h:315-344` (`wide-multiply backend selector: INT128_STRUCT, INT128_NATIVE, INT64 and auto branches`) — FND-173362
- `p521/src/tests.c:51-200` (`run_field_tests: p-1 vector, get_bounds(8), CT/VT inversion checks`) — FND-173362

## Suggested fix for FND-184003

Add `-DUSE_FORCE_WIDEMUL_INT128_STRUCT` variants of the L21-28 commands with their `check-tests` runs.

## Suggested fix for FND-173362

Add `WIDEMUL` `int128_struct` rows to `sanitizers_debian` and `msan_debian` (and `int64` to `msan_debian`), or run `p521/ci/ci.sh` under each sanitizer for all three `WIDEMUL` values; parameterize the `check_fuzz_exhaustive.sh` fuzzer step by `WIDEMUL`.
