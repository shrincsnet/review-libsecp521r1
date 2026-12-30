# Changes and sources — Add independent known-answer vectors for SHAKE256 padding and Silent Payments tags

No test reaches an absorbed length of 135 mod 136 in SHAKE256 finalize. The Silent Payments hash sites (sp/inputs, sp/sharedsecret, sp/label) only have round-trip tests. Add independently generated vectors.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds an independent FIPS 202 reference and compares secp521r1_tagged_shake256 against it at absorbed lengths 134, 135, 136, 137 and 271 so a single-byte padding regression is caught. | [FND-247902](https://shrincs.review/findings/FND-247902/) |