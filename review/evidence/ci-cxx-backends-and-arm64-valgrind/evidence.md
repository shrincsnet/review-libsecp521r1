# Recorded evidence — Extend CI to cover C++ builds of all widemul backends and ARM64 Valgrind constant-time runs

Question: Should CI compile all field backends as C++ with both g++ and clang++, and run the 21x25/modinv32 constant-time tests under Valgrind on ARM64?

## FND-184099 — C++ CI job compiles only the native 9x58 backend and skips the archive symbol allowlist

- Severity: **informational** · Reviews: 3
- Full record: [FND-184099](https://shrincs.review/findings/FND-184099/)

At commit 5576d1da the only CI job compiling p521 sources as C++ (cxx_fpermissive_debian, g++ only) leaves WIDEMUL=auto, so only the native 9x58 backend is built as C++; the INT64/21x25 and INT128_STRUCT backends are never compiled as C++, and ci.sh skips the symbol allowlist when CXX_MODE=yes.

### What is happening

This concerns libsecp521r1, not SHRINCS itself. The pinned C++ job exercises only the native 9x58 field backend. No pinned job compiles the `SECP256K1_WIDEMUL_INT64` 21x25 branch or the `SECP256K1_INT128_STRUCT` branch as C++, and none uses `clang++` for the p521 sources. Because `ci.sh` gates its archive symbol allowlist on `CXX_MODE=no`, C++ archives are never checked for the `p521_pre_g` and `p521_pre_g_261` symbols the allowlist names.

### Why it matters

Coverage gap only, not a runtime defect. The C matrix rows cover all three wide-multiply backends in C89. A C++-specific compile error or a default-visible or duplicate table definition in the INT64 or INT128_STRUCT branch, or in the C++ archive generally, would pass every current pinned job. The extern "C" plus hidden declarations in `precomputed_ecmult.h` suggest the default C++ archive keeps one external hidden definition, but no pinned C++ job inspects it.

## FND-126771 — ARM64 CI never runs modinv32 field and scalar inverses under Valgrind

- Severity: **informational** · Reviews: 3
- Full record: [FND-126771](https://shrincs.review/findings/FND-126771/)

ARM64 workflows build the 21x25/modinv32 lane without running it under Valgrind; ARM64 Valgrind jobs use modinv64. The second volatile cond_add pass in normalize_30 lacks ARM64 CI coverage. This is a test gap, not a claim that its machine code branches.

### What is happening

This finding concerns libsecp521r1's continuous-integration coverage, not the SHRINCS scheme or an arithmetic result. Three ARM64 configurations build the 21x25/modinv32 lane but never run it under Valgrind. The ARM64 jobs that do run ctime tests select 9x58/modinv64 instead, so the second update has no ARM64 CI check.

### Why it matters

This is a test-coverage defect only. The source uses a volatile barrier, and earlier records report compiled verification on other architectures. Nothing here shows an ARM64 branch. It means a future compiler lowering that depends on the post-carry sign would escape the upstream ARM64 secret-input harness.
