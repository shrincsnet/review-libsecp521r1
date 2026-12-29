# Changes and sources — Zero volatile sign-mask locals in p521_modinv64_normalize_62

The function scrubs only t[9] and leaves volatile sign masks on the stack, contradicting the README's claim about clearing secret-dependent data. Assign zero to both locals before return and cover it in a test where feasible.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modinv64_impl.h` | Zero the volatile cond_add and vcond_negate locals before returning so their secret-dependent values do not remain on the stack. | [FND-125478](https://shrincs.review/findings/FND-125478/) |