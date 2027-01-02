# Changes and sources — Test secp521r1_context_set_error_callback including NULL restore

No shipped P-521 test calls the error callback setter, so its NULL-restore behavior is unasserted. Upstream secp256k1 tests check this. The PR adds equivalent tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds a test exercising the error-callback setter with a custom callback, NULL reset, and cloned contexts, and runs it from the existing test flow. | [FND-389083](https://shrincs.review/findings/FND-389083/) |