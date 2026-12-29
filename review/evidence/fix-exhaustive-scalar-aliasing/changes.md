# Changes and sources — Make exhaustive-order scalar helpers alias-safe and match production

In scalar_low_impl.h, p521_scalar_inverse and p521_scalar_half_gcd write to the output before reading the input, which corrupts the input when r == x. The seckey parse also leaves a reduced value on failure while production zeroes it. This PR aligns the exhaustive-test implementation with scalar_impl.h.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_low_impl.h` | Copy the input scalar to a local before clearing the output in p521_scalar_inverse so in-place calls work. | [FND-121100](https://shrincs.review/findings/FND-121100/) |
| `p521/src/scalar_low_impl.h` | Save *e before writing *v in p521_scalar_half_gcd so v aliasing e no longer clobbers the input. | [FND-176264](https://shrincs.review/findings/FND-176264/) |
| `p521/src/scalar_low_impl.h` | Zero the output on a failed seckey parse using the existing cmov and zero constant, matching production. | [FND-143630](https://shrincs.review/findings/FND-143630/) |
| `p521/src/tests.c` | Add tests that inverse, inverse_var and half_gcd give the same results when called in place as with separate outputs. | [FND-121100](https://shrincs.review/findings/FND-121100/) · [FND-176264](https://shrincs.review/findings/FND-176264/) |