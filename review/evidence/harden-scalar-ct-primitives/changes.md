# Changes and sources — Stop compilers lowering scalar subtract-with-borrow and conditional-move masks into secret branches

Clang on 64-bit MIPS-III turns the native-int128 p521_u64_subb into branches on secret scalar limbs. msp430-gcc branches on the volatile flag when deriving the cmov masks. Rewrite both with a volatile borrow barrier and unsigned comparisons, and with masks built from 16-bit halves.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_impl.h` | p521_u64_subb now uses a volatile borrow-in with two 64-bit subtractions and unsigned comparisons rather than a 128-bit subtraction that clang lowered to branches on MIPS-III. | [FND-158609](https://shrincs.review/findings/FND-158609/) |
| `p521/src/scalar_impl.h` | p521_scalar_cmov derives its masks from a 32-bit broadcast of 0 - flag instead of a 64-bit subtraction that msp430-gcc lowered to branches. | [FND-276962](https://shrincs.review/findings/FND-276962/) |