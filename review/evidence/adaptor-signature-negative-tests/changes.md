# Changes and sources — Add negative tests for adaptor signatures, adapt boundary secrets and failure clearing

Adaptor completed signatures are only tested positively, no call passes t >= n, and the sig132 clearing tests use a presig whose first 66 bytes are already zero. Add the missing negative cases and a non-zero presig prefix.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Reject (R, n-s) and a flipped R parity byte on the completed even and odd adaptor signatures. | [FND-297289](https://shrincs.review/findings/FND-297289/) |
| `p521/src/test_verify.c` | Call adapt with secrets equal to n and 66 bytes of 0xff and require failure. | [FND-126695](https://shrincs.review/findings/FND-126695/) |
| `p521/src/test_verify.c` | Use a pre-signature with a non-zero first half and require the entire 132-byte output to be zero after a failed adapt. | [FND-334532](https://shrincs.review/findings/FND-334532/) |