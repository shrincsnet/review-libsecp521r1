# Changes and sources — Rewrite 9x58 normalizes_to_zero equality tests without compiler-lowered branches

On sh-elf-gcc 13.2.0 (-m2a/-m4) the three equality terms become three secret branches. Clang 21 for 32-bit PowerPC without isel emits crnor plus bc at -O2 and above. The PR computes the test through XOR/OR folding of 32-bit halves, or a value barrier, so it compiles to a register result.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_9x58_impl.h` | Compute the zero test with xor/or/shift arithmetic and a volatile final bit rather than three == comparisons, avoiding secret-dependent branches on SH and 32-bit PowerPC. | [FND-273981](https://shrincs.review/findings/FND-273981/) · [FND-183197](https://shrincs.review/findings/FND-183197/) |