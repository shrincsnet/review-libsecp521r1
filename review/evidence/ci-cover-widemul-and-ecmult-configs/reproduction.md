# Reproduction — Make CI build the p521 configurations it claims to cover

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/ci/check_repro.sh`
- `p521/ci/ci.sh`

## Cited source locations

- `p521/src/precompute_ecmult.c:18-35` (`print_fe32 (SECP256K1_WIDEMUL_INT64 vs #else)`) — FND-119017
- `p521/src/precompute_ecmult_gen.c:18-35` (`print_fe32 (identical SECP256K1_WIDEMUL_INT64 branch)`) — FND-119017
- `p521/src/field.h:28-34` (`SECP256K1_WIDEMUL_INT128 vs SECP256K1_WIDEMUL_INT64 selection`) — FND-119017
- `p521/src/field_9x58.h:21-23` (`p521_fe_storage (uint64_t n[9])`) — FND-119017
- `p521/src/field_21x25.h:21-23` (`p521_fe_storage (uint32_t n[17])`) — FND-119017
- `p521/src/precomputed_ecmult.h:26-38` (`EXHAUSTIVE_TEST_ORDER WINDOW_G 5/4/3 selection`) — FND-181701
- `p521/src/curves/secp521r1_field_mul.h:156-335` (`SECP256K1_INT128_STRUCT 9x58 field mul/sqr kernels`) — FND-181701
- `src/util.h:315-344` (`wide-multiply backend selector`) — FND-181701
- `p521/src/scalar_impl.h:28-70` (`p521_u64_addc/add3/subb 32-bit halves fallback`) — FND-181701
- `p521/src/tests_exhaustive.c:8-10` (`EXHAUSTIVE_TEST_ORDER include switch`) — FND-181701
- `p521/src/precomputed_ecmult.h:39-44` (`WINDOW_G maps to ECMULT_WINDOW_SIZE in non-exhaustive builds`) — FND-185579
- `p521/src/precomputed_ecmult_gen.h:29-34` (`default COMB_BLOCKS 11 and COMB_TEETH 6`) — FND-185579
- `p521/src/precomputed_ecmult.c:1-8` (`tracked table generated for WINDOW_G=13 with 2048 entries`) — FND-185579
- `p521/src/precomputed_ecmult_gen.c:1-7` (`tracked comb table generated for BLOCKS=11 TEETH=6 SPACING=8`) — FND-185579

## Suggested fix for FND-119017

In `p521/ci/check_repro.sh` line 41, loop `make -C p521 clean && make -C p521 ECMULT_WINDOW_SIZE=13 CFLAGS="-O2 $w" precompute` over both `""` and `"-DUSE_FORCE_WIDEMUL_INT64"` before checking `git status`, matching the script's existing 3-backend loop on lines 95–99.

## Suggested fix for FND-181701

Run `check-exhaustive-orders` with `CFLAGS='-O2 -DUSE_FORCE_WIDEMUL_INT128_STRUCT'` in the x86_64 struct row or `check_fuzz_exhaustive.sh`; the Windows driver could add the order-61 binary.

## Suggested fix for FND-185579

Wire both settings into `p521/ci/ci.sh`, `p521/Makefile` and the p521 workflow so the matrix rows build and test windows 2 and 4 and comb `(2, 5)` and `(43, 6)` tables, and add a step for the non-13 precompute path.
