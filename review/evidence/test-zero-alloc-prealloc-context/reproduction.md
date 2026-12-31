# Reproduction — Test that preallocated context creation performs no heap allocation

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/README.md:92-101` — FND-327190
- `p521/src/p521_impl.h:89-185` — FND-327190
- `p521/src/ecmult_gen_impl.h:17-137` — FND-327190
- `p521/src/test_verify.c:1080-1098` — FND-327190
- `p521/src/tests.c:648-662` — FND-327190
- `p521/src/ctime_tests.c:540-550` — FND-327190
- `p521/src/tests_exhaustive.c:173-183` — FND-327190
- `p521/src/tests_exhaustive_order_impl.h:375-384` — FND-327190
- `p521/fuzz/fuzz_p521.c:43-54` — FND-327190
- `src/secp521r1/p521/src/p521_impl.h:156-194` — FND-327190
- `src/secp521r1/p521/src/ecmult_const_impl.h:68-71` — FND-327190
- `src/secp521r1/p521/src/ecmult_gen_impl.h:17-137` — FND-327190
- `src/test/p521_tests.cpp:17-72` — FND-327190
- `src/test/p521_tests.cpp:52-161` — FND-327190

## Suggested fix for FND-327190

Provide aligned storage before starting an allocation counter. Create a context with SECP521R1_CONTEXT_NONE, require success and zero allocation attempts, then stop counting before destruction. Use ordinary creation as a positive control.
