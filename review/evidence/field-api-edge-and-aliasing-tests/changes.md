# Changes and sources — Add field API edge tests: set_int/add_int range, negate at magnitude 31, normalize_weak, aliasing

Current tests only use small constants and distinct output buffers. This PR adds direct tests at the documented limits and with r==a, out==b and similar aliasing for add, sub, sub2, mul and inv.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Add set_int/add_int checks at 0 and 0x7FFF (including a magnitude-31 input) and negate checks at m = 31. | [FND-262474](https://shrincs.review/findings/FND-262474/) · [FND-191583](https://shrincs.review/findings/FND-191583/) |
| `p521/src/tests.c` | Call normalize_weak directly on magnitude-32 inputs (a multiple of p and 64*p - 1) and check the residue. | [FND-249803](https://shrincs.review/findings/FND-249803/) |
| `p521/src/tests.c` | Add randomized aliasing checks for add, sub, sub2, mul, inv and inv_var against non-aliased results. | [FND-124286](https://shrincs.review/findings/FND-124286/) |