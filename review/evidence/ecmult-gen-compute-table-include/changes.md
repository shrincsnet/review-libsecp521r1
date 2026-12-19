# Changes and sources — Add missing scalar_impl.h include to ecmult_gen_compute_table_impl.h

The file uses p521_scalar, p521_scalar_one, p521_scalar_half and p521_scalar_get_bits_var but never includes the scalar header. Standalone compilation fails and only works in-tree because other includes mask it. Adding the include matches upstream.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_gen_compute_table_impl.h` | Include scalar_impl.h after field_impl.h so the scalar type and functions used by the table computation are always declared, regardless of include order. | [FND-113631](https://shrincs.review/findings/FND-113631/) |