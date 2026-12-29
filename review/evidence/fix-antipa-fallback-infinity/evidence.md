# Recorded evidence — Handle infinity entries in global-Z table normalization for the Antipa fallback

Question: Should p521_ge_table_set_globalz skip points at infinity so the Antipa verify fallback gives correct results for small-order points?

## FND-143336 — Antipa fallback corrupts infinity in p521_ge_table_set_globalz

- Severity: **low** · Reviews: 3
- Full record: [FND-143336](https://shrincs.review/findings/FND-143336/)

In p521_ecmult_verify_antipa's fallback (ecmult_impl.h:436-456), p521_ge_table_set_globalz calls p521_ge_set_ge_zinv on all entries, aborting under VERIFY or clearing infinity before p521_ecmult_table_apply_zinv runs, causing wrong finite results for small-order points.

### What is happening

When the Co-Z build fails on a small-order exhaustive-test curve, the fallback builds an odd-multiples table that correctly marks an infinity entry. However, it then unconditionally runs a global-Z normalization loop over every table slot. That helper asserts that each input is non-infinite in verification builds and otherwise unconditionally clears the infinity flag, turning the zeroed infinity entry into a finite point at the origin. The subsequent inverse-Z scaling step no longer skips it, and a matching wNAF digit selects the corrupted entry.

### Why it matters

For small-order points in exhaustive-test builds, verification either aborts on an assertion failure or silently computes a wrong finite point instead of infinity. Production prime-order curves cannot hit small-order infinity multiples, limiting real-world exposure.
