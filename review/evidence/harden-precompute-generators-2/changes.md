# Changes and sources — Make the table generators safe: explicit output path, error checks and overflow guards

With no arguments, the generators default to src/precomputed_*.c, which overwrites secp256k1's tables when run from the repository root. The gen generator also accepts EXHAUSTIVE_TEST_ORDER builds and writes test points over the production table. precompute_ecmult.c ignores write and close errors and exits 0. On 16-bit size_t hosts the default window size wraps allocation sizes.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/precompute_ecmult_gen.c` | Require an explicit output path instead of defaulting to src/, and refuse to compile when EXHAUSTIVE_TEST_ORDER is defined. | [FND-120018](https://shrincs.review/findings/FND-120018/) · [FND-142270](https://shrincs.review/findings/FND-142270/) |
| `p521/src/precompute_ecmult.c` | Require an explicit output path, guard the allocation size against SIZE_MAX, and write through a temp file with ferror/fclose checks before renaming onto the output. | [FND-120018](https://shrincs.review/findings/FND-120018/) · [FND-121136](https://shrincs.review/findings/FND-121136/) · [FND-136054](https://shrincs.review/findings/FND-136054/) |
| `p521/Makefile` | Pass the output paths explicitly to the generators and add a check that they fail without an output argument. | [FND-120018](https://shrincs.review/findings/FND-120018/) |