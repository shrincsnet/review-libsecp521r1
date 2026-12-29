# Recorded evidence — Clear secret-derived sign and index locals in ecmult_const table lookup

Question: Should p521_ecmult_const_table_get clear its sign and window-index locals before returning, as it already does for neg_y?

## FND-159436 — p521_ecmult_const_table_get leaves the secret window sign and index locals uncleared

- Severity: **low** · Reviews: 2
- Full record: [FND-159436](https://shrincs.review/findings/FND-159436/)

At libsecp521r1 5576d1da, p521_ecmult_const_table_get (ecmult_const_impl.h L41-58) clears neg_y but returns with its volatile sign flag and window index, both derived from the secret scalar's 5-bit window, still on the stack; the last of 105 lookups leaves the lowest window's sign and index.

### What is happening

The helper's window locals are `negative` (volatile unsigned int, L43) and `index` (unsigned int, L44), both computed from `bits`, the 5-bit window of the secret-derived scalar `s = (q + k_off)/2`. The incoming `bits` value is an argument. L57 clears only `neg_y`; `negative`, `index` and `bits` are not cleared before return. `p521_ecmult_const` calls the helper 105 times (L100-114), once per window of `s`. The final call, for group 0, leaves the lowest window's sign and index in the callee frame, and the caller's clears at L116-123 cover only its own objects.

### Why it matters

One 5-bit window does not expose the scalar and no caller reads the residue. A stale-stack read or crash dump after the call can recover that window's sign and digit index, the same class of defence-in-depth gap as an earlier accepted low finding for other helpers on the shared-secret path.
