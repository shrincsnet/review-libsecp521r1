# Changes and sources — Add fixed-byte tests for MuSig2 counter nonces and ElligatorSquared ECDH hashes

Today both are only checked for self-consistency. Add known-answer comparisons against bytes computed outside this library.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds repeatability and extra-input sensitivity checks for the counter-mode MuSig2 nonce, since none of the existing calls repeat their inputs. | [FND-125894](https://shrincs.review/findings/FND-125894/) |