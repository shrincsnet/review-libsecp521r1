# Changes and sources — Pin multi-block SHAKE256 and ElligatorSquared ECDH outputs against reference vectors

The tagged SHAKE256 multi-block squeeze path (>136 bytes) is never checked against an oracle. ElligatorSquared x-only ECDH never has its 66-byte shared X compared with a fixed value. Add deterministic vector tests for both.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds an independent SHAKE256 reference and a test comparing every output byte of secp521r1_tagged_shake256 for lengths 135 to 300, crossing the 136-byte rate boundary. | [FND-154255](https://shrincs.review/findings/FND-154255/) |