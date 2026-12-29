# Changes and sources — Add limb-range VERIFY checks to p521_fe_from_signed62 and p521_fe_from_signed30

These conversions OR shifted limbs without bounds checks. Out-of-range inputs such as {2^62,1} silently collapse to 2^62 and still pass P521_FE_VERIFY. Add entry assertions and a VERIFY-build test.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_9x58_impl.h` | Assert under VERIFY that each signed62 limb is in range (top limb below 2^25) so overflow inputs are caught instead of being merged by OR. | [FND-257569](https://shrincs.review/findings/FND-257569/) |
| `p521/src/field_21x25_impl.h` | Assert under VERIFY that each signed30 limb is in range (top limb below 2^11) so overflow inputs are caught instead of being merged by OR. | [FND-257569](https://shrincs.review/findings/FND-257569/) |