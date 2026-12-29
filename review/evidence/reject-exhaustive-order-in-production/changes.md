# Changes and sources — Fail the build when EXHAUSTIVE_TEST_ORDER is set outside the test runner

Setting EXHAUSTIVE_TEST_ORDER builds a library on synthetic off-curve small-order groups with zeroed tables, and selftest still passes. Require an explicit test-runner macro and add compile-time checks.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/precompute_ecmult.c` | Add a compile-time error when EXHAUSTIVE_TEST_ORDER is defined, and emit a WINDOW_G consistency check in the generated production branch. | [FND-126640](https://shrincs.review/findings/FND-126640/) |