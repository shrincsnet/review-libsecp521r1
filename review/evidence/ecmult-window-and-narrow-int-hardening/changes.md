# Changes and sources — Harden ecmult window macros and wNAF digit types for 16-bit int targets

P521_WINDOW_A='1&2' bypasses the compile-time checks. For WINDOW_G 15..24 on 16-bit int hosts, wNAF carries and shifts overflow, and int32_t digits are narrowed to int in several functions. Fix the macros and widen the types.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_impl.h` | Parenthesize the window macro in the range guard and static assertion so expressions like 1&2 cannot bypass the checks. | [FND-136878](https://shrincs.review/findings/FND-136878/) |
| `p521/src/ecmult_impl.h` | Use int32_t for wNAF carry/word and shift via uint32_t so large generator windows avoid signed shift overflow on 16-bit int targets. | [FND-119923](https://shrincs.review/findings/FND-119923/) |
| `p521/src/ecmult_impl.h` | Use int32_t for the digit variable in the two multiplication loops and for the table lookup index and bounds check so wide digits are not truncated. | [FND-154726](https://shrincs.review/findings/FND-154726/) · [FND-119923](https://shrincs.review/findings/FND-119923/) |
| `p521/src/precomputed_ecmult.h` | Parenthesize the window-size macro in the range guard for the same precedence safety. | [FND-136878](https://shrincs.review/findings/FND-136878/) |