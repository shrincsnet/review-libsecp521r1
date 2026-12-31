# Changes and sources — Normalize comparison results to 0/1 before they reach cmov mask arithmetic

clang-18 for m68k compiles int-valued comparisons to `seq`/`scs` plus `and #255`, so `p521_ecmult_const_table_get` and `p521_scalar_is_high` pass 255 into the cmov helpers. The mask becomes 254 and the output mixes bits from both inputs. Masking the flag with `& 1` (or normalizing it at the call sites) is cheap and safe on every target.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_const_impl.h` | Force the table-scan comparison result to 0/1 before it reaches the field cmov. | [FND-358552](https://shrincs.review/findings/FND-358552/) |
| `p521/src/field_21x25_impl.h` | Derive the cmov mask from flag & 1 so a non-canonical true value cannot corrupt the result. | [FND-358552](https://shrincs.review/findings/FND-358552/) |
| `p521/src/field_9x58_impl.h` | Derive the cmov mask from flag & 1 so a non-canonical true value cannot corrupt the result. | [FND-358552](https://shrincs.review/findings/FND-358552/) |
| `p521/src/scalar_impl.h` | Mask the scalar cmov flag to 0/1 and make is_high return a strict 0/1 so cond_negate gets a clean flag. | [FND-357452](https://shrincs.review/findings/FND-357452/) |