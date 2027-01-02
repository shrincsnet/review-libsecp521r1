# Changes and sources — Make p521_fe_impl_normalize's modulus test branch-free on 9x58

On m68k GCC 13.3.0 the C equality in the normalize p test compiles to a branch, and secret-derived points (adaptor extraction, silent-payments shared secrets) reach it. The fix folds each word arithmetically into 0 or 1, as was already done for the neighbouring function.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_9x58_impl.h` | Replace the C equality tests in p521_fe_impl_normalize with an arithmetic 0/1 equality helper so no branch depends on secret limbs. | [FND-394166](https://shrincs.review/findings/FND-394166/) |