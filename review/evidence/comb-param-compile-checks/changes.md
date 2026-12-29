# Changes and sources — Reject comb table parameters that do not match the shipped precomputed table

Overriding COMB_BLOCKS or COMB_TEETH currently compiles with at most warnings, then reads a zero-filled or mismatched table, or divides by zero when COMB_BLOCKS=0. Add compile-time range checks and a consistency check between the macros and the table dimensions.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/precomputed_ecmult_gen.h` | Reject COMB_BLOCKS outside [1, 256] and COMB_TEETH outside [1, 8] at compile time. | [FND-126195](https://shrincs.review/findings/FND-126195/) |
| `p521/src/precomputed_ecmult_gen.c` | Fail the build if the macros differ from the 11x6 dimensions this table was generated for. | [FND-174567](https://shrincs.review/findings/FND-174567/) |
| `p521/src/precompute_ecmult_gen.c` | Emit the same dimension check into the generated table file using the generator's own parameters. | [FND-174567](https://shrincs.review/findings/FND-174567/) |