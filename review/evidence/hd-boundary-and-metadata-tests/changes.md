# Changes and sources — Add HD boundary tests for seed length, depth overflow, scalar range and depth-0 metadata

Several HD guards are not exercised: seed length limits, the depth==255 overflow check in derive_priv and derive_pub, the +100 shifted xpriv parse layout around d=2^368, and the depth-0 metadata rules. Deleting any of them passes every shipped test. Add deterministic boundary tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Add test_hd_boundaries covering seed length limits, depth 255 rejection in derive_priv/derive_pub, 2^368 scalar boundary (separate and overlapping buffers), and depth-0 metadata rejection versus depth>=1 acceptance. | [FND-156026](https://shrincs.review/findings/FND-156026/) · [FND-156027](https://shrincs.review/findings/FND-156027/) · [FND-184886](https://shrincs.review/findings/FND-184886/) · [FND-281856](https://shrincs.review/findings/FND-281856/) |