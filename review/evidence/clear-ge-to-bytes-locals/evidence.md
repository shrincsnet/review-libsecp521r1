# Recorded evidence — Clear secret-derived coordinate copies in p521_ge_to_bytes

Question: Should p521_ge_to_bytes wipe its local copies of x and y before returning, given that Silent Payments scanning calls it on unpublished secret-derived points?

## FND-172478 — p521_ge_to_bytes leaves secret-derived point coordinates x and y uncleared on stack

- Severity: **low** · Reviews: 3
- Full record: [FND-172478](https://shrincs.review/findings/FND-172478/)

In libsecp521r1, p521_ge_to_bytes (group_impl.h:865-873) copies a->x and a->y to local p521_fe structs (144/168 B), normalizes and serializes them, and returns without p521_fe_clear. Silent Payments scanning (main_impl.h:635) calls it unconditionally on unpublished secret-derived points.

### What is happening

This finding is about `libsecp521r1`, not SHRINCS. In `p521/src/group_impl.h` (lines 865–873), `p521_ge_to_bytes` copies the input point's `x` and `y` coordinates into two local field-element variables (`x` and `y`), normalizes and writes them, and returns without clearing either copy. During Silent Payments recipient scanning (`p521/src/modules/silentpayments/main_impl.h`, lines 519–715), line 635 unconditionally calls `secp521r1_pubkey_save` (`p521_ge_to_bytes`) on each unpublished scan-key-derived candidate point—even when `label_lookup` is `NULL` and no output matches. Caller cleanup cannot wipe `p521_ge_to_bytes`'s local copies.

### Why it matters

Yes, as a low-severity defense-in-depth gap. It requires a local stale-stack read and does not directly recover the scan key, but it leaves normalized 521-bit coordinates of unpublished wallet scan outputs unzeroed against the library's stated scrubbing boundary.
