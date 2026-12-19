# Changes and sources — Return uint32_t from scalar bit-extraction helpers

The two helpers return unsigned int, while assumptions.h permits 16-bit int. On such targets p521_ecmult_gen truncates every 32-bit comb word and scalar_low_impl.h fails to compile. Restoring uint32_t matches upstream.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar.h` | Declare both bit-extraction helpers as returning uint32_t so full 32-bit words are preserved regardless of int width. | [FND-116612](https://shrincs.review/findings/FND-116612/) |
| `p521/src/scalar_impl.h` | Define both helpers with a uint32_t return type and cast the extracted window to uint32_t, matching the exhaustive-order implementation. | [FND-116612](https://shrincs.review/findings/FND-116612/) |