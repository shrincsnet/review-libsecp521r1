# Recorded evidence — Add Silent Payments tests for the 2323-recipient limit and scan output ordering

Question: Should the test suite exercise the sender's recipient limit and scan_outputs' write position for found_outputs?

## FND-163853 — Pinned tests never reach Silent Payments sender's 2323-recipient limit

- Severity: **informational** · Reviews: 3
- Full record: [FND-163853](https://shrincs.review/findings/FND-163853/)

Every pinned call to the P-521 Silent Payments sender passes only one or two recipients sharing one scan key, so the running group index never reaches the 2323-recipient limit. The boundary rejection and its order-restoration and output-zeroing cleanup are untested.

### What is happening

This is about libsecp521r1, not SHRINCS. The shipped tests never reach that limit. Every pinned call to the sender passes one or two recipients with one scan key, so the running group index stops at 1; the test that builds 2324 outputs calls the recipient scanner, not the sender. The limit branch and its cleanup path are therefore unexecuted.

### Why it matters

The limit is a specified boundary and error path. If the bounds comparison, order restoration, or output zeroing regressed, all shipped tests would still pass. This is a test-coverage gap, not a current implementation defect.

## FND-165005 — Pinned tests cannot detect scan_outputs writing found_outputs by matched tx position

- Severity: **informational** · Reviews: 3
- Full record: [FND-165005](https://shrincs.review/findings/FND-165005/)

At 5576d1da, pinned Silent Payments scan_outputs tests either match outputs in k order (found_idx == k) or alias every found_outputs slot to one object. Writing found_outputs[found_idx] instead of found_outputs[k] would pass all pinned tests and leave the first n_found_outputs slots unwritten.

### What is happening

This is about libsecp521r1, not SHRINCS. Every pinned test either matches outputs in the same order as the counter (`found_idx == k`), or has a single transaction output, or makes every `found_outputs` pointer name the same object. No shipped test can tell whether a result is written to `found_outputs[k]` or to `found_outputs[found_idx]`.

### Why it matters

This is a test-coverage gap, not a current implementation defect. A regression that indexed the result array by the matching transaction output position would pass all pinned tests. A caller that trusts `n_found_outputs` and reads the first entries would then see zeroed or wrong slots when matched outputs are not in k order.
