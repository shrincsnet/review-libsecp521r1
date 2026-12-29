# Changes and sources — Guard ecmult_gen comb table allocation against size_t overflow

With default COMB_BLOCKS=11 and COMB_TEETH=6, the allocation size wraps on 16-bit size_t targets that assumptions.h still permits, causing a buffer overflow. Add an overflow check or require a wider size_t.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_gen_compute_table_impl.h` | Reject comb table sizes whose byte count would overflow size_t before allocating the temporary point buffers. | [FND-158931](https://shrincs.review/findings/FND-158931/) |