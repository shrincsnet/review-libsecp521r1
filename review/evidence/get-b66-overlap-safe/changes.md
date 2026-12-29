# Changes and sources — Make p521_scalar_get_b66 safe when the output buffer overlaps the scalar

get_b66 writes bin[0..1] from d[8] before serializing d[0..7], so an output buffer inside the 72-byte scalar object corrupts the scalar and returns wrong bytes. Serializing into a local 66-byte buffer and copying at the end removes the hazard.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_impl.h` | Serialize into a local buffer after reading every limb, then copy to the output and clear the buffer, so overlapping output no longer corrupts the result. | [FND-159872](https://shrincs.review/findings/FND-159872/) |
| `p521/src/scalar.h` | Document that the output buffer of p521_scalar_get_b66 may overlap the scalar. | [FND-159872](https://shrincs.review/findings/FND-159872/) |
| `p521/src/tests.c` | Add a test that serializes a scalar over its own storage and compares against the non-overlapping encoding. | [FND-159872](https://shrincs.review/findings/FND-159872/) |