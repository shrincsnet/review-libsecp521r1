# Recorded evidence — Assert wNAF length relations in the curve generator

Question: Should gen_curve.py check_bounds() enforce WNAF_LEN == SC_BITS + 1 and WNAF_HALF_LEN >= SC_SPLIT_G + 1?

## FND-195730 — Curve generator emits the wNAF length constants without asserting their required relations

- Severity: **informational** · Reviews: 3
- Full record: [FND-195730](https://shrincs.review/findings/FND-195730/)

check_bounds() in p521/tools/gen_curve.py never asserts WNAF_LEN == SC_BITS + 1 or WNAF_HALF_LEN >= SC_SPLIT_G + 1; the four constants are literals and the only C check is STATIC_ASSERT(2 * WNAF_HALF_LEN >= WNAF_LEN).

### What is happening

This concerns the vendored P-521 library rather than SHRINCS itself. The four constants are literals copied into the header without a generator check. A future edit that changed one literal alone would still emit a header and pass every generator assertion and the single compile-time assertion; the recoder would then receive a buffer shorter than the scalar width it must cover.

### Why it matters

The values are consistent today (522 is 521 plus 1, and 265 is at least 261 plus 1). A drift would not be caught before a regenerated header reaches the recoder, so scalar multiplication could silently return a wrong result with no test failing.
