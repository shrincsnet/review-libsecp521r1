# Changes and sources — Fail the build when generator table parameters do not match the checked-in table

The checked-in generator table is built for COMB_BLOCKS=11 and COMB_TEETH=6, but the header still lets both be overridden. Any other combination compiles silently and secp521r1_ec_pubkey_create returns success with a point that is not on the curve. The fix makes precompute_ecmult_gen.c emit an #error guard into the generated file, as the parent library does, and regenerates the table.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/precomputed_ecmult_gen.h` | Adds a compile-time error when COMB_BLOCKS or COMB_TEETH differ from the values the checked-in table was generated with. | [FND-109911](https://shrincs.review/findings/FND-109911/) |
| `p521/src/precompute_ecmult_gen.c` | Defines an opt-out macro so the generator can still be built with other comb parameters to produce a new table. | [FND-109911](https://shrincs.review/findings/FND-109911/) |