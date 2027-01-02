# Changes and sources — Reject oversized iteration counts in the core arithmetic test runner

tests.c parses the iteration count with atoi and multiplies it by 2, 4 and 8. From 2^30 upward the int bounds overflow, every randomized loop runs zero times, and the program still prints ALL CORE ARITHMETIC TESTS PASSED. The runner should validate the count and fail loudly.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Parse the iteration count with strtol and exit with an error when it exceeds INT_MAX/8, so the loop bounds can no longer overflow and silently skip all randomized tests. | [FND-385564](https://shrincs.review/findings/FND-385564/) |