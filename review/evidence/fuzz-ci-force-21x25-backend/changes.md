# Changes and sources — Build both fuzzers against the 21x25 field backend in CI

The fuzz steps compile only the default 9x58 backend, so the 21x25 backend gets no fuzzing. Add a second invocation of both steps with the int64 widemul flag, optionally with -DVERIFY.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/Makefile` | Add check-fuzz-int64 and fuzz-libfuzzer-int64 targets that build and run both fuzzers with the 21x25 field backend in their own build directory, so CI can cover that backend. | [FND-179905](https://shrincs.review/findings/FND-179905/) |