# Changes and sources — Document and check the limb < 2^62 input limit of field squaring

The binding limit comes from the a_i << 2 pre-shift, but only the generator comments mention it. The header advertises a looser accumulator margin, and neither the bounds check nor the stress test would catch a widening past 2^62. The fix is to document the limit at the shift sites and assert it.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/gen_curve.py` | The emitted invariant comment now states the limbs < 2^62 input limit of squaring. | [FND-137256](https://shrincs.review/findings/FND-137256/) |
| `p521/src/curves/secp521r1_field_mul.h` | Mirrors the generator output so the header documents the squaring limb limit. | [FND-137256](https://shrincs.review/findings/FND-137256/) |
| `p521/src/field_9x58_impl.h` | Adds a VERIFY-only check that squaring inputs have every limb below 2^62. | [FND-137256](https://shrincs.review/findings/FND-137256/) |