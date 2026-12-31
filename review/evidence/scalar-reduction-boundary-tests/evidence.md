# Recorded evidence — Add boundary tests for 66-byte scalar overflow and wide reduction

Question: Should the scalar tests directly cover the 0x02-leading overflow case and exact multiples of n in the wide reduction?

## FND-207554 — No direct set_b66 overflow test for a 0x02-leading 66-byte scalar

- Severity: **informational** · Reviews: 3
- Full record: [FND-207554](https://shrincs.review/findings/FND-207554/)

No test in tests.c, test_verify.c, tests_exhaustive.c or fuzz_p521.c calls p521_scalar_set_b66 on 0x02||0^65 with an overflow assertion; tests.c checks only p521_scalar_set_b66_wide there, while public-API and wide tests pin both behaviours indirectly.

### What is happening

This is about the P-521 library's tests, not the SHRINCS protocol text. No test in p521/src/tests.c, test_verify.c, tests_exhaustive.c or fuzz_p521.c calls p521_scalar_set_b66 on a 0x02-leading 66-byte vector and asserts overflow == 1 and residue 2^521 - n. tests.c asserts the wide residue and tests overflow on n, n+1 and 0xff^66 separately; other files mask the first byte, reject through public APIs, or never form the vector.

### Why it matters

No pinned text requires a direct assertion on this call. The wrapper's contract requires overflow exactly when the input is at least n and residue modulo n. Existing tests pin both indirectly: test_verify.c lines 798 and 809 expect the 0x02 string to be rejected by secp521r1_ec_seckey_verify, which would accept it if overflow were 0 because the residue 2^521 - n is nonzero, and tests.c lines 318-322 pin the wide residue. The remaining impact is only direct interface coverage and regression localisation.

## FND-210570 — The 66-byte wide reduction has no test input that is an exact multiple of n and folds to zero

- Severity: **informational** · Reviews: 3
- Full record: [FND-210570](https://shrincs.review/findings/FND-210570/)

The boundary block in p521/src/tests.c reaches the 66-byte wide reduction with n+1, 2^521 and 0xff^66, none of which makes the folded sum equal n. No input shows it returning zero for a non-zero input. Every exact multiple k*n, k in 1..128, does; only k=1 is reached, with a zero top part.

### What is happening

This is not about SHRINCS itself. Three of the listed inputs reach the wide reduction, only two carry a non-zero top part, and in neither does the sum land on n. Every exact multiple of n that fits in 66 bytes, k times n for k from 1 to 128, folds to a sum of exactly n and must come out as zero. Only k of 1 is reached, and its top part is zero, so a fold with a non-zero top part whose sum lands on n is never run.

### Why it matters

Modestly. The listed inputs already reach the largest sum the fold can produce and the subtract-when-equal case at a zero top part, so ordinary carry mistakes are caught. What no input shows is the reduction returning zero for a non-zero 66-byte string, the state callers read as an unusable nonce or key. A change that goes wrong only when a folded sum lands on n would pass today.
