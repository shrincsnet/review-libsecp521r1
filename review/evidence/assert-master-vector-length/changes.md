# Changes and sources — Enforce expected byte lengths for generated test vectors

gen_moduledata.py accepts truncated even-length hex and emits a shorter p521_rv_shake_master[]. test_verify.c then reads past its end at fixed offsets. Add per-key length checks in the generator and compile-time size assertions in the test.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/gen_moduledata.py` | Added an expected-length table and a check that runs on all vector files before the header is written, so a truncated vector aborts generation. | [FND-122913](https://shrincs.review/findings/FND-122913/) |
| `p521/src/test_verify.c` | Added compile-time size checks for the vector arrays compared with fixed-size memcmp calls, so a short array breaks the build instead of causing an over-read. | [FND-122913](https://shrincs.review/findings/FND-122913/) |