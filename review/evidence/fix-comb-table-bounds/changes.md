# Changes and sources — Fix out-of-bounds comb table writes and guard COMB_TEETH range

Both precompute_ecmult_gen.c and the exhaustive tests pass &arr[0][0] into p521_ecmult_gen_compute_table, which writes past the inner array (undefined behavior in ISO C). Separately, building with COMB_TEETH >= 9 overflows the stack array tooth_pts[8] without VERIFY. The PR fixes the pointer usage and adds a range guard.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/precompute_ecmult_gen.c` | Pass the address of the whole table to the generator instead of &table[0][0], which it indexes past the first inner array. | [FND-116527](https://shrincs.review/findings/FND-116527/) |
| `p521/src/tests_exhaustive_order_impl.h` | Same fix for the exhaustive-test table setup call. | [FND-116527](https://shrincs.review/findings/FND-116527/) |
| `p521/src/precomputed_ecmult_gen.h` | Reject COMB_TEETH outside 1..8 at compile time so the generator's 8-entry stack buffer cannot overflow when VERIFY is off. | [FND-116527](https://shrincs.review/findings/FND-116527/) |