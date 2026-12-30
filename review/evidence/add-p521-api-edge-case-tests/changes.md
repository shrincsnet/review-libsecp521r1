# Changes and sources — Add edge-case tests for pubkey_negate and the plain compact signature parser

pubkey_negate is called only once on a valid key, so its failure and illegal-callback paths are untested. The compact signature parser's overflow path is reachable only through a fuzz gate that cannot be satisfied. Add direct unit tests for both.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Add a helper covering pubkey_negate with NULL and all-zero pubkeys (illegal callback counted, output zeroed) plus a negate round-trip, and call it from the existing suite. | [FND-120693](https://shrincs.review/findings/FND-120693/) |
| `p521/src/test_verify.c` | Feed secp521r1_ecdsa_signature_parse_compact 132 bytes of 0xff and check it returns 0 and clears the signature. | [FND-126360](https://shrincs.review/findings/FND-126360/) |