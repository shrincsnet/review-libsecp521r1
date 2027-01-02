# Changes and sources — Add Schnorr verify vectors where the nonce point equals P or -P

verify accepts these signatures, but no default-build test constructs the coincidence. The PR adds fixed vectors for both cases, plus one-off negatives.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds a test that hand-builds valid Schnorr signatures with R = P and R = -P, checks verify accepts them, and checks an off-by-one s is rejected. | [FND-390058](https://shrincs.review/findings/FND-390058/) |