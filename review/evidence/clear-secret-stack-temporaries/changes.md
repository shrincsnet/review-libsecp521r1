# Changes and sources — Wipe secret-dependent stack temporaries in group and ecmult code

p521_ecmult leaves wNAF digit buffers and the scalar copy on the stack, including the secret tweak on the keypair_tweak_add path. p521_gej_impl_rescale leaves the squared projective blind zz. p521_gej_impl_add_ge, p521_gej_impl_double and p521_ge_impl_set_gej leave secret-dependent field elements unwiped. This contradicts the README's stated scrubbing behaviour.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_impl.h` | Clear the wNAF scalar copy, split-G scalar halves, and the wNAF digit buffers in p521_ecmult so secret tweak digits do not stay on the stack. | [FND-110796](https://shrincs.review/findings/FND-110796/) |
| `p521/src/group_impl.h` | Clear zz in p521_gej_impl_rescale, and the field-element temporaries (plus the degenerate flag) in p521_gej_impl_add_ge, p521_gej_impl_double and p521_ge_impl_set_gej. | [FND-108164](https://shrincs.review/findings/FND-108164/) · [FND-108185](https://shrincs.review/findings/FND-108185/) |