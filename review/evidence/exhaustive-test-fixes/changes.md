# Changes and sources — Fix exhaustive tests: alignment-dependent scratch size and missing small-group key check

test_ecmult_multi_scratch fails when ALIGNMENT is 34 or more because it hardcodes 16 bytes per object. The exhaustive builds also accept public keys outside the tested subgroup, which upstream rejects. This PR fixes both and rewords the suite comment to say the generators, not the curves, have prime order.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests_exhaustive.c` | Use ALIGNMENT - 1 per scratch object instead of a hardcoded 16 so the max-points check holds for any alignment. | [FND-268324](https://shrincs.review/findings/FND-268324/) |
| `p521/src/eckey_impl.h` | In exhaustive-order builds, key parsing now rejects points outside the small tested group; it is a no-op otherwise. | [FND-328964](https://shrincs.review/findings/FND-328964/) |
| `p521/src/tests_exhaustive_order_impl.h` | Reword the suite comment (generators, not curves, have prime order) and add a test that parsing accepts only keys in the tested group. | [FND-328964](https://shrincs.review/findings/FND-328964/) |