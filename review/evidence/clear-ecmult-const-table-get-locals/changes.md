# Changes and sources — Clear secret-derived sign and index locals in ecmult_const table lookup

The constant-time table lookup clears neg_y but leaves the volatile sign flag and window index, both derived from the secret scalar window, on the stack. This conflicts with the README's stack-scrubbing statement.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_const_impl.h` | Zero the secret-derived sign flag and window index before returning from the table lookup, matching the existing neg_y clear. | [FND-159436](https://shrincs.review/findings/FND-159436/) |