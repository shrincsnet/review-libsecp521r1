# Changes and sources — Add boundary tests for 66-byte scalar overflow and wide reduction

There is no direct test of p521_scalar_set_b66 on 0x02||0^65 with an overflow assertion. There is also no 66-byte wide reduction input that is an exact multiple of n and folds to zero. Add both boundary cases.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Directly test p521_scalar_set_b66 on 0x02\|\|0^65 for overflow == 1 and the expected residue. | [FND-207554](https://shrincs.review/findings/FND-207554/) |
| `p521/src/tests.c` | Check the 66-byte wide reduction returns zero for k*n with k in {2, 3, 127, 128}. | [FND-210570](https://shrincs.review/findings/FND-210570/) |