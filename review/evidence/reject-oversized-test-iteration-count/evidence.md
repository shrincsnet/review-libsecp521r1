# Recorded evidence — Reject oversized iteration counts in the core arithmetic test runner

Question: Should the core arithmetic test binary reject iteration counts large enough to overflow its int loop bounds instead of silently reporting a pass?

## FND-385564 — test_core with a count of 2^30 or more runs no randomized test yet prints ALL CORE ARITHMETIC TESTS PASSED

- Severity: **informational** · Reviews: 2
- Full record: [FND-385564](https://shrincs.review/findings/FND-385564/)

tests.c reads its iteration count with atoi and no upper limit. From 2^30 the int loop bounds 4*, 8* and 2*g_count overflow, every randomized loop runs zero times, and the program reports a pass in 5 ms, also on a library with a seeded arithmetic bug that count 1 catches.

### What is happening

g_count is an int with no upper limit. On the tested compilers, at 2^30 the products 4*g_count and 8*g_count wrap to 0 and 2*g_count to INT_MIN; at INT_MAX they are -4, -8 and -2. Each loop condition is false at once, so no randomized identity, Half-GCD, split or group check runs (8*g_count already wraps from 2^28). UBSan reports the overflow at all three lines.

### Why it matters

A developer who asks for the longest run gets the weakest one and a pass line. Three seeded bugs (fe_cmp_var sign, fe_storage_cmov mask, scalar_split_g shift) abort at counts 1 and 64 but pass at 2^30 and INT_MAX. The library's results are not affected.
