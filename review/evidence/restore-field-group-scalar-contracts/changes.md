# Changes and sources — Restore function contracts in the port's field, group and scalar headers

The port's field.h, group.h and scalar.h declare dozens of functions with no comments, while upstream documents them, including magnitude bounds and preconditions like bzinv = 1/Z and b not infinity. Breaking these gives silently wrong results. Copy and adapt the upstream comments.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field.h` | Document magnitude bounds (including the limit of 8 for mul/sqr), aliasing rules and normalization requirements that were previously enforced only by VERIFY checks. | [FND-352735](https://shrincs.review/findings/FND-352735/) |
| `p521/src/group.h` | Document preconditions such as b not being infinity for add_ge and the bzinv requirement for add_zinv_var, plus rzr, infinity and aliasing behaviour of the point functions. | [FND-351033](https://shrincs.review/findings/FND-351033/) |
| `p521/src/scalar.h` | Add contracts for the scalar functions whose behaviour is clear from the port's code (set_b66, seckey check, add, cadd_bit, is_high, cmov). | [FND-351033](https://shrincs.review/findings/FND-351033/) |