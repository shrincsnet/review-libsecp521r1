# Recorded evidence — Read inp_g_sc before invoking the callback in ecmult_multi_simple_var

Question: Should p521_ecmult_multi_simple_var copy *inp_g_sc into a local before calling cb, so it behaves like the batched Strauss path?

## FND-369449 — p521_ecmult_multi_simple_var defers reading inp_g_sc across cb, diverging from the batched path

- Severity: **low** · Reviews: 4
- Full record: [FND-369449](https://shrincs.review/findings/FND-369449/)

In p521/src/ecmult_impl.h, p521_ecmult_multi_simple_var saves the raw inp_g_sc pointer (L497) and reads it after cb returns (L510/L517), while batched Strauss evaluates inp_g_sc * G before cb (L674-675). Mutating aliased cbdata diverges across scratch sizes.

### What is happening

This finding is not about SHRINCS itself; it concerns `rbitcoin-org/libsecp521r1`. In `p521/src/ecmult_impl.h`, line 497 saves only the pointer `g_sc = inp_g_sc` after checking zero. Line 504 calls `cb` before lines 510 or 517 read `*g_sc`. If `inp_g_sc` overlaps mutable `cbdata` and `cb` changes or zeros it, the fallback uses the mutated scalar while the batched path uses the original. Output aliasing `r` with `inp_g_sc` stays safe because `*r = acc` runs at lines 520 and 691.

### Why it matters

No current caller triggers this, so no existing security property breaks. Still, the function returns different points depending solely on scratch size or `n`, conflicting with the equivalence checked in `p521/src/tests_exhaustive.c` lines 124–149 and upstream `secp256k1_ecmult_multi_simple_var`.
