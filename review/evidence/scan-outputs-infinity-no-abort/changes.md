# Changes and sources — Do not abort recipient_scan_outputs when spend_pubkey + t_k*G is infinity

In this case the function aborts and wipes earlier matches, so it misses valid labeled outputs. Skip the unlabeled candidate, still test the output against the label lookup, and finish returning 1 with the matches found so far.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/silentpayments/main_impl.h` | When spend_pubkey + t_k*G is infinity, skip only the unlabeled comparison and test each tx output directly against label_lookup, instead of returning 0 and wiping found_outputs. | [FND-161291](https://shrincs.review/findings/FND-161291/) |
| `p521/src/test_verify.c` | Add a regression test that builds a spend key with spend + t_0*G == infinity and checks that the labeled output is still found. | [FND-161291](https://shrincs.review/findings/FND-161291/) |