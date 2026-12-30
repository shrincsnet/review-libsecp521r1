# Changes and sources — Add negative-input tests for key parsing, secret-key bounds and silent-payments labels

Add negative cases for secp521r1_silentpayments_recipient_label_parse: reserved bits, x >= p and an off-curve x. Pre-fill the output pubkey before failed secp521r1_ec_pubkey_parse calls and assert it is zeroed. Run the bad_keys loop over the tweak, adaptor and silent-payments secret-key entry points.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds negative label_parse tests (reserved bits, x = p, off-curve x) asserting a return of 0 and a zeroed output label. | [FND-154202](https://shrincs.review/findings/FND-154202/) |