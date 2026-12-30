# Changes and sources — Document callback pointer lifetime and public-input precondition

Add the upstream lifetime sentence to the Silent Payments label_lookup callback docs, adapted to 66-byte tweaks and noting that the pointer must not point into label66. Document beside the p521_scalar_inverse_var declaration that its input must be public, and that secret paths must use the constant-time inverse.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/include/secp521r1_silentpayments.h` | States that the pointer returned by label_lookup must not alias label66 and must stay valid until the scan call returns. | [FND-118094](https://shrincs.review/findings/FND-118094/) |
| `p521/src/scalar.h` | Records that p521_scalar_inverse_var is variable-time and must only receive public scalars. | [FND-174629](https://shrincs.review/findings/FND-174629/) |