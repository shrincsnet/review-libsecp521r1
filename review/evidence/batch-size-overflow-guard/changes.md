# Changes and sources — Guard Strauss batch point count against 32-bit size_t overflow

P521_ECMULT_MAX_POINTS_PER_BATCH (5,000,000) lets chunk * 16 * sizeof(p521_ge) exceed 2^32 on 32-bit targets. Only the sole caller's p521_strauss_max_points prevents it today.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_impl.h` | Reject chunk sizes whose points table allocation size would overflow size_t, so 32-bit builds cannot request a wrapped (too small) scratch allocation. | [FND-134535](https://shrincs.review/findings/FND-134535/) |