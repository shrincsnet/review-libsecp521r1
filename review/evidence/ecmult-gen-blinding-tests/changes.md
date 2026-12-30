# Changes and sources — Test ecmult_gen blinding behavior and guard context rebuilds

Re-blinding is only tested once on fresh contexts, the SHAKE256 transcript has no oracle, and the failure branch of the final consistency check is never hit. Add these tests, an assert in the build function, and a header note.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/reference.py` | Adds gen_blind_derive, an independent hashlib.shake_256 model of the raw p521/gen_blind/1 blinding transcript, plus sanity assertions in check_all. | [FND-154701](https://shrincs.review/findings/FND-154701/) |