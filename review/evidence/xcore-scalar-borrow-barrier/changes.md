# Changes and sources — Add value barriers to scalar subtract-borrow and cond_negate against xcore branch lowering

Clang 22 targeting xcore lowers the borrow arithmetic in p521_u64_subb and the flag use in cond_negate into 27 forward branches across 5 secret routines at -O1 to -O3. Passing the borrow bits and flag through the volatile mask pattern already used in the same file removes them.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_impl.h` | Pass the borrow-in and the intermediate and output borrow bits of p521_u64_subb through volatile locals so they are not lowered into secret-dependent branches. | [FND-394451](https://shrincs.review/findings/FND-394451/) |
| `p521/src/scalar_impl.h` | Read the negation flag in p521_scalar_cond_negate through a volatile local and compute the returned sign arithmetically (1 - 2 * flag), which gives the same value without a comparison. | [FND-394451](https://shrincs.review/findings/FND-394451/) |