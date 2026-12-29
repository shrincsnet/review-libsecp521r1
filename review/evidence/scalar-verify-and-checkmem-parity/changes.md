# Changes and sources — Add missing VERIFY and checkmem guards to scalar helpers

p521_scalar_cmov lacks the destination definedness check and the trailing scalar VERIFY that the field and low-order versions have. The signed62/signed30 scalar conversion helpers lack range VERIFY on inputs and outputs. Adding them restores parity and costs nothing outside VERIFY builds.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_impl.h` | Include checkmem.h and add the destination memory check plus trailing scalar verification to p521_scalar_cmov, matching the field and exhaustive scalar versions. | [FND-180310](https://shrincs.review/findings/FND-180310/) |
| `p521/src/scalar_impl.h` | Verify the scalar input in both to_signed helpers and the scalar output in both from_signed helpers so the range bound no longer depends on callers. | [FND-220168](https://shrincs.review/findings/FND-220168/) |