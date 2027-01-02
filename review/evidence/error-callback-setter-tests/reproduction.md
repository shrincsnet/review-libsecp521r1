# Reproduction — Test secp521r1_context_set_error_callback including NULL restore

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/p521_impl.h:233-241` (`secp521r1_context_set_error_callback definition, NULL-fun default and static-context guard`) — FND-389083
- `p521/include/secp521r1.h:154-158` (`exported declaration of secp521r1_context_set_error_callback`) — FND-389083
- `p521/src/test_verify.c:1-1` (`file-level search: zero context_set_error_callback calls; set_illegal_callback at L332, L754, L778, `) — FND-389083
- `p521/src/tests.c:1-1` (`file-level search: zero context_set_error_callback calls in tests.c`) — FND-389083
- `p521/src/tests_exhaustive.c:1-1` (`file-level search: zero context_set_error_callback calls; error_callback only passed by address`) — FND-389083
- `p521/src/tests_exhaustive_order_impl.h:1-1` (`file-level search: zero context_set_error_callback calls`) — FND-389083
- `p521/fuzz/fuzz_p521.c:1-1` (`file-level search: zero context_set_error_callback calls in the fuzz target`) — FND-389083
- `p521/tools/gen_testdata.py:1-1` (`file-level search: zero context_set_error_callback references in the test-data generator`) — FND-389083
- `p521/src/ctime_tests.c:1-1` (`file-level search: zero context_set_error_callback calls in the constant-time harness`) — FND-389083

## Suggested fix for FND-389083

Add tests that set a custom error callback and read the stored pointer back, pass NULL and check the pointer returns to the library default, call the setter on the static context and expect the illegal-callback path, and clone a context and check the callback survives.
