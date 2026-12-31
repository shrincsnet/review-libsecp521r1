# Changes and sources — Add secret-byte, rejection and failure-zeroing tests for Schnorr and adaptor signing

All current signing vectors use secret scalar 3, so mistakes in secret bytes 0 to 64 of the mask function go unnoticed. No test checks invalid keypairs, invalid adaptor points, empty messages or failure zeroing. Add a paired known-answer test with two full-width scalars, plus negative and boundary tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds checks that Schnorr signing and adaptor presigning fail on zeroed keypairs, invalid adaptor points and NULL messages with non-zero length, zero their output on failure, and accept empty messages. | [FND-266628](https://shrincs.review/findings/FND-266628/) |