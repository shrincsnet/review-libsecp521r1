# Recorded evidence — Reject builds that define both INT128 and INT64 wide-multiply macros

Question: Should the build fail when SECP256K1_WIDEMUL_INT128 and SECP256K1_WIDEMUL_INT64 are both defined?

## FND-354243 — Dual wide-mul macros silently enlarge p521_fe in declaration units

- Severity: **low** · Reviews: 2
- Full record: [FND-354243](https://shrincs.review/findings/FND-354243/)

When both SECP256K1_WIDEMUL_INT128 and SECP256K1_WIDEMUL_INT64 are defined, field.h selects field_9x58.h while curves/secp521r1.h sets P521_FE_N to 21; a declaration-only unit compiles with p521_fe 168 bytes instead of 72, while implementation units fail at modinv64.h:21.

### What is happening

This is an implementation issue in rbitcoin-org/libsecp521r1, not in the SHRINCS scheme. When both wide-multiplication macros are defined, field.h selects field_9x58.h while the curve header selects the INT64 branch, so P521_FE_N becomes 21 and p521_fe has n[21] uint64_t, 168 bytes, instead of the intended 9-limb p521_fe of 72 bytes. A translation unit that only includes declaration headers compiles silently with that size; only implementation units fail at p521/src/modinv64.h, line 21.

### Why it matters

Any build or embedding that defines both macros can link code that agrees with the library on symbol names but not on p521_fe, p521_fe_storage or p521_ge_storage sizes. In the declaration-only case there is no diagnostic before the size mismatch is exposed. Supported default 9x58 and 21x25 builds are unaffected because src/util.h defines only one macro.
