# Changes and sources — Use explicit 32-bit types for wNAF and bit extraction, and static-assert int width

assumptions.h allows 16-bit int and WINDOW_G up to 24, but wNAF consumers narrow digits to int and scalar_get_bits_var truncates at windows of 17 or more. This PR switches these paths to int32_t/uint32_t and adds compile-time guards.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/precomputed_ecmult.h` | Add a compile-time check that rejects generator windows above 14 when int is narrower than 32 bits, avoiding undefined shifts and truncated digits. | [FND-131237](https://shrincs.review/findings/FND-131237/) · [FND-119533](https://shrincs.review/findings/FND-119533/) · [FND-125990](https://shrincs.review/findings/FND-125990/) · [FND-131815](https://shrincs.review/findings/FND-131815/) · [FND-144412](https://shrincs.review/findings/FND-144412/) |