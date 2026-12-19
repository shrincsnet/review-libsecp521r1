# Changes and sources — Tighten field storage verification and correct normalization and modinv bound comments

p521_fe_from_storage masks off high bits before the verification runs, so values above p silently map to a different field element. Separately, the pass-1 top-limb bound is TOPM+(2m-1), not TOPM, and p521_modinv64_normalize_62 needs a modulus of at least 2^496. This PR adds the check and fixes the comments.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_9x58_impl.h` | from_storage now asserts (VERIFY builds) that the unused high bits of the top storage word are zero, and the normalize comment states the true pass-1 top-limb bound. | [FND-115955](https://shrincs.review/findings/FND-115955/) · [FND-115609](https://shrincs.review/findings/FND-115609/) |
| `p521/src/field_21x25_impl.h` | from_storage now asserts (VERIFY builds) that the unused high bits of the top storage word are zero instead of silently masking them. | [FND-115955](https://shrincs.review/findings/FND-115955/) |
| `p521/src/modinv64_impl.h` | Documents that normalize_62 requires a modulus of at least 2^496. | [FND-115718](https://shrincs.review/findings/FND-115718/) |
| `p521/src/modinv64.h` | Documents the minimum modulus size of 2^496 in the modinfo struct. | [FND-115718](https://shrincs.review/findings/FND-115718/) |