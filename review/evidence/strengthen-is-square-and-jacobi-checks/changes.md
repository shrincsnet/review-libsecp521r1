# Changes and sources — Restore the sqrt cross-check in is_square_var and bound limbs in jacobi32

The VERIFY wrapper for is_square_var asserts only that the result is 0 or 1, which is always true, and so cannot catch a wrong Jacobi sign. The jacobi32 routine assumes limbs are at most 2^30-1 but never checks it, and a non-canonical limb flips the result. Restore the upstream cross-check and add the limb bound to the VERIFY checks and docs.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_impl.h` | The VERIFY wrapper for is_square_var now compares the backend result with p521_fe_sqrt on a weakly normalized copy, rather than asserting a tautology. | [FND-288664](https://shrincs.review/findings/FND-288664/) |
| `p521/src/modinv32_impl.h` | Asserts that each input limb is at most 2^30-1 so out-of-range limbs are caught instead of silently flipping the Jacobi sign. | [FND-158502](https://shrincs.review/findings/FND-158502/) |
| `p521/src/modinv32.h` | Documents the required [0, 2^30) limb range for p521_jacobi32_maybe_var. | [FND-158502](https://shrincs.review/findings/FND-158502/) |
| `p521/src/tests.c` | Adds a check that is_square_var agrees with sqrt on 5*2^29, which exercises the new cross-check (and the limb-range case on 32-bit builds). | [FND-288664](https://shrincs.review/findings/FND-288664/) · [FND-158502](https://shrincs.review/findings/FND-158502/) |