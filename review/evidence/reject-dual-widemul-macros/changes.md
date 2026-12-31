# Changes and sources — Reject builds that define both INT128 and INT64 wide-multiply macros

With both macros defined, field.h picks the 9x58 field while secp521r1.h sets P521_FE_N to 21, so declaration-only translation units see a 168-byte p521_fe instead of 72. Add an explicit compile-time check and make the selection order consistent.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field.h` | Fail the build early when both wide-multiply macros are defined, before the curve header can pick a mismatched limb layout. | [FND-354243](https://shrincs.review/findings/FND-354243/) |