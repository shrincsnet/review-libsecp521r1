# Changes and sources — Add Silent Payments tests for zero-match scans, multiple scan keys and zero-sum sender keys

No shipped test reaches the zero-match scan success path, the labeled no-match exit, or the zero-sum rejection in sender_create_outputs. Deleting that rejection, or returning a positive count on no match, changes no test result. The PR adds these tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds a two-scan-key scan test covering exact matches, label lookup, and zero-match scans that must return 1 with no found outputs. | [FND-388594](https://shrincs.review/findings/FND-388594/) |
| `p521/src/test_verify.c` | Adds sender tests where secret keys sum to zero mod n (seckeys, seckey+keypair, swapped) and asserts failure, zeroed outputs and restored recipient order. | [FND-390575](https://shrincs.review/findings/FND-390575/) |