# Changes and sources — Test that preallocated context creation performs no heap allocation

The README promises no heap allocation with caller-provided memory, but the vector suite uses the allocating constructor and the link test only checks for success. Add a test with an allocation counter.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds an allocation-counting test proving preallocated context creation makes no malloc-family calls, with ordinary creation as a positive control. | [FND-327190](https://shrincs.review/findings/FND-327190/) |