# Changes and sources — Use fixed-width and size_t types where 16-bit int breaks HD index and table sizes

secp521r1_hd_derive_priv and derive_pub take an unsigned int index, which drops the hardened bit (bit 31) on 16-bit int targets. Separately, the ecmult table size is narrowed to int, which gives shift UB and overflow for WINDOW_G 17..24. Both come from the same assumption gap, and the fix is to use the correct integer types.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/include/secp521r1_hd.h` | The HD derive_priv and derive_pub index parameters are now uint32_t, with <stdint.h> included, so the hardened bit (bit 31) survives on 16-bit int targets. | [FND-116375](https://shrincs.review/findings/FND-116375/) |
| `p521/src/modules/hd/main_impl.h` | The implementations of derive_priv and derive_pub now match the uint32_t index in the header. | [FND-116375](https://shrincs.review/findings/FND-116375/) |
| `p521/src/test_verify.c` | The HD tests pass uint32_t indices and also check that derive_pub rejects a hardened index that carries a low-bit value. | [FND-116375](https://shrincs.review/findings/FND-116375/) |
| `p521/src/ecmult_compute_table_impl.h` | table_size and the loop index are now size_t, so the shift cannot overflow int for large window sizes. | [FND-116708](https://shrincs.review/findings/FND-116708/) |
| `p521/src/precompute_ecmult.c` | The table size and print_table's size and loop index are now size_t, and the array bound is printed with %lu and an unsigned long cast. | [FND-116708](https://shrincs.review/findings/FND-116708/) |