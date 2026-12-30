# Changes and sources — Add known-answer tests for long Schnorr messages and RFC 6979 nonce options

No known-answer test uses a message long enough to reach the third SHAKE256 block in the Schnorr challenge. No test calls the RFC 6979 nonce function with extra data, algo16 tags or retry counters. Add independently computed vectors and port the upstream nonce tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds Schnorr sign/verify tests for 48 to 100 byte messages that cross the third SHAKE256 block boundary in the challenge hash. | [FND-164644](https://shrincs.review/findings/FND-164644/) |
| `p521/src/test_verify.c` | Adds direct tests of the RFC 6979 nonce generator for all NULL/non-NULL combinations of extra data and algorithm tag, distinct tags, and consecutive retry draws, with parameter lengths documented in comments. | [FND-245064](https://shrincs.review/findings/FND-245064/) |