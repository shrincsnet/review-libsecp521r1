# Changes and sources — Add Schnorr tests for NULL aux_rand, sk = n-1 and malformed signature encodings

Current tests always pass non-NULL, non-zero aux_rand32 and a low-byte secret key, and verify has only one negative check. Add tests for NULL vs zero aux, sk = n-1, and malformed R, s and pubkey inputs.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds a Schnorr edge-case test covering NULL vs zero aux_rand32 for sign and presign, sk = n - 1, and malformed R, s and pubkey inputs to verify. | [FND-120817](https://shrincs.review/findings/FND-120817/) · [FND-120912](https://shrincs.review/findings/FND-120912/) |