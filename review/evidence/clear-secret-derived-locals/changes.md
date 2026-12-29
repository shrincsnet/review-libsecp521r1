# Changes and sources — Clear secret-derived field locals and masks on stack before returning

Three functions leave secret-dependent intermediates on the stack. These are the field difference in p521_fe_equal, the 11 field locals in the Jacobian+affine add used in Silent Payments scanning, and the volatile sign masks in the 21x25 modinv normalization. Add the explicit clears to match the rest of the code base.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_impl.h` | p521_fe_equal now saves the zero-check result, clears its local difference, then returns the saved value. | [FND-172515](https://shrincs.review/findings/FND-172515/) |
| `p521/src/group_impl.h` | The mixed-addition fast path in p521_gej_impl_add_ge_var now clears its field locals on both the early-return and the normal-return paths. | [FND-125790](https://shrincs.review/findings/FND-125790/) |
| `p521/src/modinv32_impl.h` | p521_modinv32_normalize_30 now zeroes the volatile sign masks (and the non-volatile copy) next to the existing clear of the temporary vector. | [FND-131216](https://shrincs.review/findings/FND-131216/) |