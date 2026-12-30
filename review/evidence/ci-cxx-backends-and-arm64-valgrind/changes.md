# Changes and sources — Extend CI to cover C++ builds of all widemul backends and ARM64 Valgrind constant-time runs

The C++ job only builds the native 9x58 backend with g++ and skips the symbol allowlist. ARM64 Valgrind jobs only exercise modinv64, so the modinv32 field and scalar inversions are never run under Valgrind on ARM64. This PR adds the missing CI matrix rows and an adapted symbol check.

| File | Reason | Findings |
| --- | --- | --- |
| `ci/ci.sh` | Print CXX_MODE, CXX and CXXFLAGS in the environment summary so C++ and backend-specific jobs can be reproduced from their logs. | [FND-184099](https://shrincs.review/findings/FND-184099/) · [FND-126771](https://shrincs.review/findings/FND-126771/) |