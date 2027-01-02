# Changes and sources — Include the portability assumptions header from modinv32_impl.h

perf/fe_bench_one.c reaches modinv32_impl.h through field_21x25_impl.h without ever compiling the shift assertions. Including the header from the inversion file fixes this for all current and future units. The change is one line and does not alter emitted code.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modinv32_impl.h` | Include assumptions.h so the shift and conversion static asserts are compiled in every unit that uses the 32-bit inversion code, including the field benchmark. | [FND-389104](https://shrincs.review/findings/FND-389104/) |