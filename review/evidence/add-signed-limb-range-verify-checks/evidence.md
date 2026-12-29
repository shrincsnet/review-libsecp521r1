# Recorded evidence — Add limb-range VERIFY checks to p521_fe_from_signed62 and p521_fe_from_signed30

Question: Should the signed-limb conversion functions assert that each input limb is in range, so overflow inputs fail under VERIFY instead of being silently corrupted?

## FND-257569 — p521_fe_from_signed62 and p521_fe_from_signed30 omit limb-range VERIFY checks and corrupt overflow limbs

- Severity: **low** · Reviews: 4
- Full record: [FND-257569](https://shrincs.review/findings/FND-257569/)

p521_fe_from_signed62 (field_9x58_impl.h:386-399) and p521_fe_from_signed30 (field_21x25_impl.h:345-362) omit per-limb VERIFY_CHECK bounds and OR shifted limbs, silently corrupting overflow inputs ({2^62,1} -> 2^62; {2^30,1} -> 2^30) while passing P521_FE_VERIFY.

### What is happening

This issue is not about SHRINCS itself; it is about rbitcoin-org/libsecp521r1. Neither p521_fe_from_signed62 nor p521_fe_from_signed30 checks under VERIFY that each input limb lies in 0 to 2^62 - 1 (top limb below 2^25) or 0 to 2^30 - 1 (top limb below 2^11). Both cast signed limbs to unsigned and merge adjacent shifted limbs with bitwise OR. When any lower limb is negative or exceeds its limb width, its upper bits collide with the next limb instead of carrying, silently producing a wrong normalized field element below p that still passes P521_FE_VERIFY.

### Why it matters

All current in-tree callers pass outputs freshly normalized by p521_modinv64 or p521_modinv32, so no production path triggers this today. However, a direct internal caller, test, or future inversion regression passing an out-of-range limb receives a silently corrupted field value without triggering any VERIFY assertion.
