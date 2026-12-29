# Changes and sources — Make 21x25 is_zero and set_bytes_limit comparisons branchless

On or1k-elf-gcc 13.2.0 and avr-gcc 7.3.0, the limb-OR zero test and the three equality terms in set_bytes_limit compile to conditional branches on secret data. The PR replaces the compares with a branchless mask or fold sequence, so the result no longer depends on the compiler choosing a conditional move.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_21x25_impl.h` | Add a small mask-based nonzero helper and use it in is_zero so the zero test is not a compare the compiler can lower to a branch. | [FND-294986](https://shrincs.review/findings/FND-294986/) · [FND-295354](https://shrincs.review/findings/FND-295354/) |
| `p521/src/field_21x25_impl.h` | Compute the three overflow terms in set_bytes_limit with the same mask helper and combine them with bitwise operators. | [FND-293379](https://shrincs.review/findings/FND-293379/) |
| `p521/src/ctime_tests.c` | Cover the value p being rejected and zero being parsed and detected as zero, with secret-tainted input. | [FND-293379](https://shrincs.review/findings/FND-293379/) · [FND-294986](https://shrincs.review/findings/FND-294986/) · [FND-295354](https://shrincs.review/findings/FND-295354/) |