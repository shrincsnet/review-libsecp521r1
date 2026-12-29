# Changes and sources — Zero volatile secret-derived locals before returning from scalar helpers

These three helpers store secret-dependent predicates in volatile locals and never clear them, so the values stay in dead stack slots after return. Adding a direct zeroing store to each helper is a small, compiler-independent fix, and the same one-line change applies to the low-order scalar variant.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_impl.h` | Zero vnonzero in negate, vflag in cmov and vodd in half before returning, so the secret-derived predicates do not stay on the stack. | [FND-165351](https://shrincs.review/findings/FND-165351/) · [FND-171642](https://shrincs.review/findings/FND-171642/) |
| `p521/src/scalar_low_impl.h` | Zero vflag at the end of the exhaustive-test cmov so it matches the main implementation. | [FND-171642](https://shrincs.review/findings/FND-171642/) |