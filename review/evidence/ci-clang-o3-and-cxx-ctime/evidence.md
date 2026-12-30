# Recorded evidence — Add clang -O3 and C++ constant-time jobs to CI

Question: Should CI run the Valgrind constant-time harness under clang -O3 for both field backends and in a C++ build?

## FND-179309 — Pinned CI runs no uninstrumented clang -O3 or LTO ctime_tests, and never clang -O3 for the 21x25 lane

- Severity: **informational** · Reviews: 3
- Full record: [FND-179309](https://shrincs.review/findings/FND-179309/)

The only clang -O3 build of p521/src/ctime_tests.c is the MSan job's default int128/9x58 lane; the multi-lane matrix runs ctime under Valgrind at -O2, and no pinned script uses LTO. A volatile-barrier removal that lowers to a branch only at clang -O3 (GRV-081816) is not covered for modinv32/21x25.

### What is happening

No. The multi-backend matrix leaves the compiler flags unset, so the harness is built at -O2 and run under Valgrind. The only clang -O3 build of the harness is the MemorySanitizer job's default 9x58 lane; its 21x25 lane never gets a clang -O3 build. The -O3 benchmark steps run only the test and benchmark targets, not the constant-time target. No workflow or build script enables link-time optimization.

### Why it matters

With the volatile barriers present the two modular-inverse normalisations compile branch-free; removing them has been observed to produce a secret-dependent branch at clang -O3. The CI matrix would not exercise that lowering for the 21x25 lane at all, and for the 9x58 lane only in an instrumented MemorySanitizer build rather than the plain -O3 build where the branch appears.

## FND-184820 — C++ CI job skips ctime_tests in CXX_MODE, so no pinned job runs a C++ constant-time build

- Severity: **informational** · Reviews: 3
- Full record: [FND-184820](https://shrincs.review/findings/FND-184820/)

At 5576d1da the only pinned CI job compiling the p521 sources as C++, cxx_fpermissive_debian, inherits CTIMETESTS=yes and WITH_VALGRIND=yes, but p521/ci/ci.sh runs ctime_tests only when CXX_MODE=no; it also skips the header export check, so no pinned C++ job runs the constant-time harness.

### What is happening

The only pinned job that compiles the p521 sources as C++, `cxx_fpermissive_debian`, sets `CC: g++`, `CFLAGS: -fpermissive -g` and `CPPFLAGS: -DSECP256K1_CPLUSPLUS_TEST_OVERRIDE`, and inherits the workflow-level `CTIMETESTS: yes` and `WITH_VALGRIND: yes`. Because `CXX_MODE=yes`, `ci.sh` skips the Valgrind/MSan ctime step and the header export check in that job, so no pinned job runs the constant-time harness or the export check on a C++-compiled p521 library. The other C++ invocations compile headers only, and the remaining p521 jobs use C compilers.

### Why it matters

Informational: C-mode jobs run the harness across the three wide-multiply backends, so the arithmetic and backends are covered as C. What is not covered is the C++ translation of the same sources: a C++-only secret-dependent branch or a default-visible symbol in the compiled library would pass every pinned job.
