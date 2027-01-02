# Recorded evidence — Add pubkey load, combine and parse boundary tests

Question: Should the public-key tests cover off-curve and out-of-range keys, n = 0 and duplicate-key combine, and overlapping parser buffers?

## FND-388852 — Shipped tests never pass an off-curve or out-of-range opaque public key to secp521r1_pubkey_load

- Severity: **informational** · Reviews: 3
- Full record: [FND-388852](https://shrincs.review/findings/FND-388852/)

libsecp521r1 5576d1da: the only key the shipped tests make secp521r1_pubkey_load reject is the all-zero one. Its y = 0 test and its curve test both reject that key, so removing the curve check or a coordinate range check breaks no test. Three one-byte changes to a valid key would catch it.

### What is happening

The shipped tests make this function reject only one key: the all-zero one. The y = 0 test and the curve test both
reject that key, so either can go missing unnoticed. The range checks are never triggered at all. Removing the curve
check, the x range check or the y range check from the loader therefore breaks no shipped test. Tests with bad encodings
stop in the parser, which has its own checks. The one off-curve test changes a Silent Payments summary, which is checked
by separate code.

### Why it matters

No runtime defect is claimed; the loader is correct. But these checks keep a damaged stored key out of ECDH and
verification, and a refactor could drop one without any test failing.

## FND-388147 — No test calls secp521r1_ec_pubkey_combine with a zero key count, so its rejection path is untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-388147](https://shrincs.review/findings/FND-388147/)

All four test calls to secp521r1_ec_pubkey_combine pass n = 2 (test_link.c L148, test_verify.c L846, tests_exhaustive_order_impl.h L273 and L279). The n == 0 rejection at p521_impl.h L768 (illegal callback, return 0, output zeroed at L767) and the NULL-entry check at L773 are called by no test.

### What is happening

This finding is not about SHRINCS itself: it is about the P-521 library the project depends on. No test in that library calls the public-key combine function with a zero key count, so neither the illegal callback, nor the zero return, nor the zeroed output of that rejection is exercised anywhere. The NULL-entry check is likewise never reached with a NULL entry.

### Why it matters

The zero-count rejection is the only guard that turns a call with no keys into a defined failure. If that check were removed, reordered after the loop, or its output zeroing dropped, no test would notice. The same repository's older secp256k1 test suite does call its combine function with a zero count, so the omission is specific to the P-521 tests.

## FND-391625 — No pinned test combines identical keys on the real P-521 curve

- Severity: **informational** · Reviews: 3
- Full record: [FND-391625](https://shrincs.review/findings/FND-391625/)

The four pinned calls to secp521r1_ec_pubkey_combine pass n = 2 but none combines identical keys on the real P-521 curve: test_verify.c pairs P with -P, test_link.c pairs pk with the x = 0 point, and tests_exhaustive_order_impl.h runs only the small exhaustive curves.

### What is happening

All four pinned test calls pass two keys, and none adds a point to itself on the real P-521 curve. One test combines a point with its negation and expects failure; one combines a key with the x = 0 point and only checks that the call succeeds; the exhaustive-order suite does include equal pairs against the tweak-add result, but it is compiled only for the small test orders 7, 17 and 61. No shipped test combines two copies of the same key on the real curve or compares the output with an independent doubling, such as tweak_mul by 2.

### Why it matters

The doubling branch is correct in the pinned code, so this is a coverage gap only. An edit to the equal-point branch, or to the loop state after the first addition, would pass every shipped real-curve test.

## FND-389688 — No pinned P-521 test, vector or fuzz case passes a partially overlapping buffer to the public-key parsers

- Severity: **informational** · Reviews: 3
- Full record: [FND-389688](https://shrincs.review/findings/FND-389688/)

Every test and fuzz call of the P-521 public-key and label parsers passes a separate input buffer; the regular tests, constant-time harness and test-data generator call neither. No test or vector passes a partly overlapping input, so that boundary is untested.

### What is happening

This finding is not about SHRINCS itself. Every test and fuzz call of these parsers in the library passes an input buffer that is a different object from the output: p521/src/test_verify.c lines 82, 127, 512, 605, 680 and 861-875 use local arrays or constant tables with a local object, and p521/fuzz/fuzz_p521.c lines 74-85, 204-205 and 233 do the same. The regular tests, the constant-time harness and the test-data generator call neither parser. No case places the input partly inside the output, so the boundary where an input byte lies in the output is never exercised.

### Why it matters

A change that cleared the output after reading the input would alter the result of a partly overlapping call and still pass every test. The gap is informational: the current order is as recorded in the earlier finding on the same parser.
