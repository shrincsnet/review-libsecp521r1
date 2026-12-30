# Changes and sources — Include util.h in generated curve headers and fail on unknown limb width

Both generated headers choose limb constants from SECP256K1_WIDEMUL_* macros without including util.h. When included first, they fall into a bare #else and produce the wrong field layout, wrong b and G, or shrunken structs. The generator should emit the include, an explicit check for each width, and an #error otherwise.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/gen_curve.py` | Generator now emits the util.h include, selects the 64-bit set only when SECP256K1_WIDEMUL_INT128 is defined, and emits an #error otherwise. | [FND-340088](https://shrincs.review/findings/FND-340088/) |
| `p521/src/curves/secp521r1.h` | Regenerated-equivalent output: includes util.h, uses an explicit INT128 check for the 9x58 constants, and errors on unknown settings. | [FND-340088](https://shrincs.review/findings/FND-340088/) |
| `p521/src/curves/p521_exhaustive_groups.h` | Include util.h so the limb-width macros are defined even when this header is included first, avoiding the wrong 32-bit constants on 64-bit builds. | [FND-342084](https://shrincs.review/findings/FND-342084/) |