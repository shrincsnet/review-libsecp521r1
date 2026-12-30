# Changes and sources — Add boundary and magnitude tests for field operations

Several field primitives have a single test call at low magnitude or on random inputs only. Deterministic cases would catch mutations such as a wrong sub2 constant or a weakened cmp_var. All are additions to p521/src/tests.c.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Adds a small helper plus deterministic field tests for sqr of 2^521-1, storage constant packing, cmp_var boundaries, high-magnitude sub/sub2, fe_equal at magnitudes 0 and 30, and fe_clear. | [FND-121401](https://shrincs.review/findings/FND-121401/) · [FND-121399](https://shrincs.review/findings/FND-121399/) · [FND-121135](https://shrincs.review/findings/FND-121135/) · [FND-121290](https://shrincs.review/findings/FND-121290/) · [FND-121652](https://shrincs.review/findings/FND-121652/) · [FND-263615](https://shrincs.review/findings/FND-263615/) · [FND-121648](https://shrincs.review/findings/FND-121648/) |