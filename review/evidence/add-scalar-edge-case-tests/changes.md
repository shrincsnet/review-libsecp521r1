# Changes and sources — Add edge-case tests for scalar helpers

Several scalar helpers are only tested on narrow inputs, or their results are discarded. Mutations such as dropping loop iterations, truncating the limb checks, or ignoring the add overflow return would all pass today. Add targeted tests covering the boundary cases for the 9x64 and small-order builds.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Assert add return values, in-place cadd_bit wraparound, single-bit is_zero/is_one on every limb, cond_negate value and sign, and full-width shr_int behavior. | [FND-120914](https://shrincs.review/findings/FND-120914/) · [FND-121773](https://shrincs.review/findings/FND-121773/) · [FND-257562](https://shrincs.review/findings/FND-257562/) · [FND-182461](https://shrincs.review/findings/FND-182461/) · [FND-267940](https://shrincs.review/findings/FND-267940/) · [FND-304631](https://shrincs.review/findings/FND-304631/) |
| `p521/src/tests_exhaustive_order_impl.h` | Check cond_negate and shr_int for every small-order scalar value. | [FND-182461](https://shrincs.review/findings/FND-182461/) · [FND-267940](https://shrincs.review/findings/FND-267940/) |