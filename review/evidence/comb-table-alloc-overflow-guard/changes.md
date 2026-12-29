# Changes and sources — Guard comb-table allocation size against size_t overflow

With teeth=6 and blocks=524288, the byte count wraps to 0 on 32-bit size_t, causing an out-of-bounds write. An explicit overflow check makes the allocator fail safely.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_gen_compute_table_impl.h` | Reject block/teeth combinations whose table allocation size would overflow size_t before multiplying and allocating, preventing a zero-byte allocation followed by out-of-bounds writes. | [FND-129939](https://shrincs.review/findings/FND-129939/) |