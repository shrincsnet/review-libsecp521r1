# Changes and sources — Clear secret-dependent scratch variables in field and group helpers

Several helpers leave secret-dependent temporaries on the stack: modinv32's zeta, the 21x25 and 9x58 mul/sqr inner arrays, the Z-inverse in set_all_gej_var, and address-taken field elements in the group add, double and rescale helpers. This PR adds the missing clears, matching what sibling functions already do.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modinv32_impl.h` | Clear the secret-dependent zeta tracking variable along with the other temporaries at the end of p521_modinv32. | [FND-115480](https://shrincs.review/findings/FND-115480/) |
| `p521/tools/gen_curve.py` | Make the generator emit explicit clears of the local result scratch (t[21] for 21x25, t0..t8 for 9x58) after the final copy in every mul/sqr inner function. | [FND-108872](https://shrincs.review/findings/FND-108872/) · [FND-117120](https://shrincs.review/findings/FND-117120/) |
| `p521/src/curves/secp521r1_field_mul.h` | Apply the generator output: clear t (21x25) or t0..t8 (9x58, native and struct 128-bit paths) after copying to r in both mul and sqr. | [FND-108872](https://shrincs.review/findings/FND-108872/) · [FND-117120](https://shrincs.review/findings/FND-117120/) |