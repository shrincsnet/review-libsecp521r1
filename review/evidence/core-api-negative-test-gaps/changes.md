# Changes and sources — Close negative-test gaps in tweak, recovery, keypair and MuSig2 tests

Several rejection paths are untested or tested with a vacuous assertion. Add the missing negative cases and refill the out66 buffer so the NULL-keypair check can fail.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds multiplicative tweak >= n rejection checks for seckey and pubkey tweak_mul. | [FND-115972](https://shrincs.review/findings/FND-115972/) |
| `p521/src/test_verify.c` | Adds recoverable compact parse checks with r >= n and s >= n, asserting failure, no illegal callback, and a zeroed output struct. | [FND-124509](https://shrincs.review/findings/FND-124509/) |
| `p521/src/test_verify.c` | Adds a keypair_sec NULL-keypair check on a buffer freshly filled with 0x55 so it can really fail. | [FND-113317](https://shrincs.review/findings/FND-113317/) |
| `p521/src/test_verify.c` | Adds a MuSig2 partial_sign call using a secnonce generated for the other signer's key, expecting failure, plus a positive control. | [FND-125964](https://shrincs.review/findings/FND-125964/) |