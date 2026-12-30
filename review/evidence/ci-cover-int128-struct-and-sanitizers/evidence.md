# Recorded evidence — Add CI lanes that compile the INT128_STRUCT field kernel with frame limits and sanitizers

Question: Should CI build the INT128_STRUCT 9x58 field kernel under -Wframe-larger-than and under ASan/UBSan/MSan?

## FND-184003 — CI -Wframe-larger-than gate never compiles the INT128_STRUCT field kernel

- Severity: **informational** · Reviews: 3
- Full record: [FND-184003](https://shrincs.review/findings/FND-184003/)

At commit 5576d1da, check_fuzz_exhaustive.sh L21-28 sets -Wframe-larger-than=6144/5120 only for the default native-INT128 lane and -DUSE_FORCE_WIDEMUL_INT64; no pinned job builds the INT128_STRUCT 9x58 kernel at P521_WINDOW_A=4 or =2, so the lane with the larger frames is never gated.

### What is happening

On the x86_64 gcc and clang runners the default flags select `SECP256K1_INT128_NATIVE` (`src/util.h` L326-329), so these gates compile only the native 128-bit body of `p521_fe_mul_inner` and `p521_fe_sqr_inner` (`p521/src/curves/secp521r1_field_mul.h` L88-155). No pinned job compiles the `SECP256K1_INT128_STRUCT` body (L156-335) at `P521_WINDOW_A=4` or `=2`, and none applies a frame bound to it anywhere: the struct rows (`.github/workflows/ci.yml` L395, L844-867; `.github/workflows/p521-bench.yml` L37) run `p521/ci/ci.sh`, which leaves `P521_WINDOW_A` at 6 (`p521/src/ecmult_impl.h` L27-28), and `p521/ci/check_repro.sh` L95-99 builds it for Valgrind ctime without a bound.

### Why it matters

Coverage gap only, not a runtime defect. The struct body runs at the default window and under Valgrind ctime. But the lane MSVC-x64 and 64-bit targets without a 128-bit type select automatically (`src/util.h` L330-340) has larger frames (240 B versus 48 B for the squaring kernel), so a frame regression there at `P521_WINDOW_A=4` or `=2` would pass every pinned job.

## FND-173362 — CI sanitizer jobs never compile the 9x58 INT128_STRUCT field-mul branch under ASan/UBSan or MSan

- Severity: **informational** · Reviews: 3
- Full record: [FND-173362](https://shrincs.review/findings/FND-173362/)

At PIN-EXT-ext-libsecp521r1, -DVERIFY runs on all three secp521r1_field_mul.h branches, but no ASan/UBSan/MSan job forces WIDEMUL=int128_struct: the 9x58 struct body (L156-335) is never sanitized, and MSan covers only the native branch, not 21x25.

### What is happening

This is a CI-matrix gap, not an arithmetic defect. The workflow runs `-DVERIFY` field tests on all three bodies, but no ASan/UBSan or MSan job compiles the `SECP256K1_INT128_STRUCT` body, and no MSan job compiles the 21x25 `SECP256K1_WIDEMUL_INT64` body: the sanitizer jobs leave `WIDEMUL` at `auto`, so x86_64 clang selects only the native branch and the i686 ASan/UBSan rows only 21x25.

### Why it matters

Yes, at informational severity. `SECP256K1_INT128_STRUCT` is the fallback for 64-bit compilers without a native 128-bit type and for 64-bit MSVC, and uses `src/int128_struct_impl.h`. Memory or undefined-behaviour regressions there, or MSan findings on 21x25, would escape the sanitizer jobs. Valgrind ctime covers all three via `check_repro.sh`, but that is a different tool.
