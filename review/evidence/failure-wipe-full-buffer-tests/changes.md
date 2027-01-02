# Changes and sources — Test that failing adaptor, ellsq and label routines zero the whole output buffer

These routines wipe a literal 66 or 132 bytes on failure, but the existing tests only check the return value. A half-length wipe would pass every shipped test. The PR adds failing calls that pre-fill the output with a marker and then check every byte.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Add failing calls of adaptor_extract, recipient_label_create and ellsq_create that pre-fill the output with a marker and check every byte is zeroed afterwards. | [FND-390456](https://shrincs.review/findings/FND-390456/) |