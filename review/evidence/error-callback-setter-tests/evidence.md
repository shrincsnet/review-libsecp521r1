# Recorded evidence — Test secp521r1_context_set_error_callback including NULL restore

Question: Should the tests cover secp521r1_context_set_error_callback, including restoring the default when NULL is passed?

## FND-389083 — No P-521 test calls secp521r1_context_set_error_callback, so its NULL-fun restore is unasserted

- Severity: **informational** · Reviews: 3
- Full record: [FND-389083](https://shrincs.review/findings/FND-389083/)

p521/src/p521_impl.h L233-241 defines secp521r1_context_set_error_callback; no pinned test calls it (zero occurrences in test_verify.c, tests.c, tests_exhaustive*.c, fuzz_p521.c, gen_testdata.py, ctime_tests.c). Upstream src/tests.c L270, L318 call it and check the NULL reset.

### What is happening

This finding is not about SHRINCS itself. No test in the P-521 library calls this setter: the verification tests, the regular tests, the exhaustive-order tests, the fuzz target, the constant-time harness and the test-data generator contain zero occurrences, and the whole library tree has only the declaration and the definition. The only callback setter any test calls is the illegal-callback setter. The upstream secp256k1 test calls its error-callback setter twice, once with a custom function and once with NULL, and checks the stored pointer after each; the P-521 port carries neither call.

### Why it matters

The NULL branch is the only thing that keeps the stored function pointer from becoming NULL, which would turn a later error-callback call into a NULL call. Because no test calls the setter, removing that branch, dropping the static-context refusal, or storing the wrong function pointer would fail no test; no context-clone test checks that a custom error callback survives either.
