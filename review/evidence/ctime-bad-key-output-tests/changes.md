# Changes and sources — Document and test failure-output behavior for secret-key functions

State in the headers that most functions zero their outputs on failure, while ecdh and ellsq_xdh write the hash of scalar one. Extend ctime_tests.c section 10 to cover seckey_negate, tweak_add and tweak_mul with invalid keys, out-of-range tweaks and zero-sum tweaks, asserting 66 zero bytes after each failure. Add the secret-limb cadd_bit known-answer case at bit 0 with r = 2^512-1.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ctime_tests.c` | Adds a secret all-ones 512-bit cadd_bit carry-chain check and invalid-key / failing-tweak cases for seckey negate, tweak_add and tweak_mul that assert zeroed 66-byte output. | [FND-157416](https://shrincs.review/findings/FND-157416/) · [FND-210143](https://shrincs.review/findings/FND-210143/) |
| `p521/include/secp521r1.h` | Documents that the secret-key negate and tweak functions return 0 and zero their 66 output bytes on failure. | [FND-126140](https://shrincs.review/findings/FND-126140/) · [FND-157416](https://shrincs.review/findings/FND-157416/) |