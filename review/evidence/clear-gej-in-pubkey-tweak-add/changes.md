# Changes and sources — Clear the secret-derived Jacobian point in p521_eckey_pubkey_tweak_add

The additive tweak function passes a secret tweak to p521_ecmult and leaves the resulting Jacobian point on the stack. The sibling multiplicative function clears its point. Adding the same p521_gej_clear call makes the two consistent.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/eckey_impl.h` | Wipe the stack-local Jacobian point on every return path of p521_eckey_pubkey_tweak_add, as the multiplicative tweak helper already does. | [FND-139320](https://shrincs.review/findings/FND-139320/) |