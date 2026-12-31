# Changes and sources — Add negative and multi-scan-key tests for Silent Payments

label_serialize and create_labeled_spend_pubkey each have only one positive test. The per-scan-key counter restart in the sender is never exercised. Add error-path tests and a multi-scan-key sender test.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds rejection tests for bad magic, y == 0, off-curve labels, an invalid spend pubkey, and a spend pubkey equal to the negated label. | [FND-156028](https://shrincs.review/findings/FND-156028/) |
| `p521/src/test_verify.c` | Adds a sender test with three interleaved recipients over two scan keys and scans with each key to confirm every output is found with the expected k. | [FND-328779](https://shrincs.review/findings/FND-328779/) |