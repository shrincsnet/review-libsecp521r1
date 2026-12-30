# Reproduction — Extend CI to cover C++ builds of all widemul backends and ARM64 Valgrind constant-time runs

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `ci/ci.sh`

## Cited source locations

- `p521/src/field.h:28-34` (`SECP256K1_WIDEMUL_INT128 vs INT64 field include`) — FND-184099
- `src/util.h:315-344` (`wide-multiply backend selector`) — FND-184099
- `p521/src/precomputed_ecmult.h:39-44` (`const p521_pre_g and p521_pre_g_261 declarations`) — FND-184099
- `p521/src/modinv32_impl.h:59-105` (`p521_modinv32_normalize_30`) — FND-126771
- `p521/src/ctime_tests.c:31-58` (`run_modinv_ctime_tests (field inversion)`) — FND-126771
- `p521/src/ctime_tests.c:93-111` (`run_field_scalar_group_ctime_tests (scalar inversion)`) — FND-126771
- `p521/src/scalar_impl.h:401-474` (`p521_scalar_inverse and the modinv32 lane`) — FND-126771
- `p521/src/field_21x25_impl.h:364-378` (`p521_fe_impl_inv and p521_const_modinfo_fe`) — FND-126771
- `p521/src/field.h:28-34` (`field backend selection`) — FND-126771
- `src/util.h:315-339` (`WIDEMUL selection`) — FND-126771
- `p521/README.md:60-75` (`Security Highlights: constant-time secret paths verified under Valgrind ctime_tests`) — FND-126771

## Suggested fix for FND-184099

Add `WIDEMUL=int64` and `WIDEMUL=int128_struct` rows and a `clang++` row to `cxx_fpermissive_debian`, and run an adapted archive symbol check inspecting `p521_pre_g` and `p521_pre_g_261`.

## Suggested fix for FND-126771

Add an ARM64 job with `WIDEMUL=int64`, `WITH_VALGRIND=yes`, and `CTIMETESTS=yes`. Run both field and scalar inversions, and inspect the second `cond_add` sequence at `-O2` and `-O3` with the limbs and sign treated as secret.
