# Recorded evidence — Add Silent Payments tests for zero-match scans, multiple scan keys and zero-sum sender keys

Question: Should the Silent Payments tests cover zero-match scans, labeled no-match exits, multiple scan keys in one transaction, and sender keys that sum to zero?

## FND-388594 — Silent Payments scan tests never assert zero-match success or labeled no-match exit

- Severity: **informational** · Reviews: 3
- Full record: [FND-388594](https://shrincs.review/findings/FND-388594/)

None of the 11 secp521r1_silentpayments_recipient_scan_outputs test sites asserts a valid zero-match scan (return 1, *n_found_outputs == 0), reaches labeled no-match exit (SIZE_MAX / L705-709), or tests two scan keys in one transaction. Returning k > 0 at L714 passes every shipped test.

### What is happening

This is not about SHRINCS; it is about the Silent Payments module of `libsecp521r1`. None of the eleven call sites of `secp521r1_silentpayments_recipient_scan_outputs` in `p521/src/test_verify.c`, `p521/src/ctime_tests.c`, or `p521/fuzz/fuzz_p521.c` asserts a valid zero-match scan, executes the labeled no-match exit, or scans a transaction paying two distinct scan keys to check output isolation. Every positive test uses the single scan key that created the outputs and asserts at least one match, while the fuzz harness discards the return code.

### Why it matters

Changing line 714 to `return (k > 0)` makes every valid zero-match scan fail with 0, yet passes every shipped test. The sole labeled scan matches both outputs and never exercises a label-batch miss or no-match loop exit.

## FND-390575 — No pinned test makes the silentpayments sender secret-key sum zero, leaving the L236-239 rejection untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-390575](https://shrincs.review/findings/FND-390575/)

All five pinned calls of secp521r1_silentpayments_sender_create_outputs pass valid keys that sum to a non-zero scalar or fail at set_b66_seckey on one invalid key before the sum loop, so the L236-239 zero-sum rejection is never reached and deleting it would change no shipped test result.

### What is happening

All five pinned calls pass one seckey, one keypair, or one invalid key. test_verify.c L522 and L611 pair seckey 0x11111 with a keypair for 0x22222 (sum 0x33333). L593 and ctime_tests.c L525 pass zero, exact n or 0xff^66, which fail at p521_scalar_set_b66_seckey (L212-217) before the sum test. ctime_tests.c L392 passes one valid seckey. tests.c, tests_exhaustive.c and tests_exhaustive_order_impl.h never call the sender; fuzz case 6 only parses labels and scans outputs. Deleting L233-239 would pass every shipped test.

### Why it matters

The guard is correct at the pin, so this is a coverage gap only: an edit that dropped the zero test or the return would change behaviour for cancelling keys and no shipped test would fail.
