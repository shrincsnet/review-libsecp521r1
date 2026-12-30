# Changes and sources — Add clang -O3 and C++ constant-time jobs to CI

The only clang -O3 ctime build is the MSan job on one backend, and the C++ job skips ctime_tests entirely. Add matrix rows so both gaps are covered, including the 21x25 lane.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/ci/ci.sh` | Stop skipping the constant-time harness when CXX_MODE=yes so C++ builds (and any clang -O3 matrix rows using caller CFLAGS) run it under Valgrind or MSan. | [FND-184820](https://shrincs.review/findings/FND-184820/) · [FND-179309](https://shrincs.review/findings/FND-179309/) |