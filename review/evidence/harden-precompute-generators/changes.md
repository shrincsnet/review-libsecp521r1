# Changes and sources — Fix table-generator limb formatting, array indexing, tooth bound and OOM leak

Four small, independent defects sit in the offline precomputation tools. The generator formats 32-bit limbs through an `unsigned int` cast, passes `&table[0][0]` and writes past the inner array, accepts any `COMB_TEETH` value, and leaks one table on the OOM path. One PR can fix all four, and each fix can be checked by building the generators.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/precompute_ecmult_gen.c` | Print limbs with PRIx32 (no unsigned int cast) and use a flat table indexed as b * COMB_POINTS + p so no inner-array bound is crossed. | [FND-115624](https://shrincs.review/findings/FND-115624/) · [FND-116124](https://shrincs.review/findings/FND-116124/) |
| `p521/src/tests_exhaustive_order_impl.h` | Compute the comb table into a flat buffer and copy it row by row into the 2D table instead of passing &table[0][0]. | [FND-116124](https://shrincs.review/findings/FND-116124/) |
| `p521/src/precomputed_ecmult_gen.h` | Reject COMB_TEETH outside [1,8] at preprocessing time so the generator's fixed-size tooth array cannot overflow. | [FND-115372](https://shrincs.review/findings/FND-115372/) |
| `p521/src/precompute_ecmult.c` | Free both tables before returning on allocation failure, matching the fopen failure path. | [FND-113772](https://shrincs.review/findings/FND-113772/) |