# Changes and sources — Wipe the scalar-derived `bits` local in p521_ecmult_gen

A stack probe recovered the exact `bits` value, which holds scalar bits, after p521_ecmult_gen returned. Add a compiler-resistant clear of `bits` at the end of each block or after the loop.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_gen_impl.h` | Declare `bits` at function scope, reset it per block, and wipe it with the explicit memclear helper at the end so no scalar-derived bits remain on the stack. | [FND-171052](https://shrincs.review/findings/FND-171052/) |