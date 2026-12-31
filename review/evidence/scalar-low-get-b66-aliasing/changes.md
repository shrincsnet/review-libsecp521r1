# Changes and sources — Fix p521_scalar_get_b66 in the exhaustive-test scalar when output overlaps input

In the exhaustive-test build `p521_scalar` is a 4-byte integer. `p521_scalar_get_b66` memsets the 66-byte output before reading `*a`. If `a` lies inside `bin`, the scalar is zeroed first and the serialized output is all zero. Reading `*a` into a local before the memset fixes this.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_low_impl.h` | Copy *a into a local before clearing the output so overlapping input and output serialize correctly. | [FND-357206](https://shrincs.review/findings/FND-357206/) |
| `p521/src/tests_exhaustive_order_impl.h` | Add an in-place serialization check for every scalar (including 1) where the scalar lives inside the output buffer. | [FND-357206](https://shrincs.review/findings/FND-357206/) |