# Recorded evidence — Add negative and multi-scan-key tests for Silent Payments

Question: Should Silent Payments have tests for label error paths and for senders with recipients under two distinct scan keys?

## FND-156028 — Silent Payments label_serialize and create_labeled_spend_pubkey lack negative tests

- Severity: **informational** · Reviews: 3
- Full record: [FND-156028](https://shrincs.review/findings/FND-156028/)

In libsecp521r1 (5576d1da), secp521r1_silentpayments_recipient_label_serialize and _create_labeled_spend_pubkey each have only 1 positive call in p521/src/test_verify.c (lines 511, 514) and zero negative tests.

### What is happening

Zero tests verify rejection of bad magic bytes, off-curve/`y == 0` coordinates, or `B_spend + (-label) == O` across all five C test files and the fuzzer.

### Why it matters

A regression deleting the magic check, curve check, or point-at-infinity check would pass every test in the repository. Current runtime checks properly reject both tested invalid cases.

## FND-328779 — No test creates Silent Payments outputs for two distinct scan keys, leaving the counter restart untested

- Severity: **informational** · Reviews: 2
- Full record: [FND-328779](https://shrincs.review/findings/FND-328779/)

The sender sorts recipients by scan key and restarts the output counter k at 0 for each new scan key. Every test call of the sender uses one scan key, at most two recipients sharing it, and the fuzz harness never calls the sender, so the restart and per-group shared secret never run.

### What is happening

The code sorts the recipients and starts a new group whenever the scan key changes, recomputing the shared secret and setting k back to 0. But every test hands the sender recipients with one and the same scan key, and the fuzzing harness never calls the sender. So the step that starts a second group has never run in any test.

### Why it matters

If that step went wrong, for example if k were not reset or the groups were formed in a different order than the recipient scans in, a payment to a second recipient would go to an output that recipient never finds. All shipped tests would still pass, because none has two scan keys.
