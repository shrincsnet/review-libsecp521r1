# Changes and sources — Compute the p521_scalar_cond_negate sign without a comparison

The current `2 * (flag == 0) - 1` return expression compiles to a conditional jump on flag with gcc 14.2 at -O0, -Og and -Os, which makes the library's own `make check-ctime` fail. A comparison-free expression removes the branch.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_impl.h` | Return 1 - 2 * flag so the sign is computed without a comparison that gcc can turn into a jump on the flag. | [FND-119695](https://shrincs.review/findings/FND-119695/) · [FND-120127](https://shrincs.review/findings/FND-120127/) |
| `p521/src/ctime_tests.c` | Check the returned sign matches the flag while keeping the secret flag untouched by branches. | [FND-119695](https://shrincs.review/findings/FND-119695/) · [FND-120127](https://shrincs.review/findings/FND-120127/) |