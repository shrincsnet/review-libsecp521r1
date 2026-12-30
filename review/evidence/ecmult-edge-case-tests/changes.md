# Changes and sources — Cover ecmult infinity, Antipa fallback, and split-generator edge cases in tests

Several branches in p521_ecmult_const, p521_ecmult and p521_ecmult_verify_antipa are untested, so mutations survive. Add targeted tests for each, and fix the Antipa doubling-count comment.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests_exhaustive_order_impl.h` | Include the infinity base point (index 0) in the small-order ecmult_const loop, as its comment intends. | [FND-265142](https://shrincs.review/findings/FND-265142/) |
| `p521/src/tests_exhaustive.c` | Add full-order tests for ecmult_const on infinity, Antipa with infinity/equal points and w == 0, generator-only split scalars, dense bit patterns, and the generator-only ecmult check. | [FND-265142](https://shrincs.review/findings/FND-265142/) · [FND-122260](https://shrincs.review/findings/FND-122260/) · [FND-241425](https://shrincs.review/findings/FND-241425/) · [FND-289153](https://shrincs.review/findings/FND-289153/) · [FND-297285](https://shrincs.review/findings/FND-297285/) |
| `p521/src/ecmult.h` | State the doubling count as loop calls versus finite-point doublings so it matches the implementation comments. | [FND-184520](https://shrincs.review/findings/FND-184520/) |