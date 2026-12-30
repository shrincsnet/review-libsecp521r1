# Changes and sources — Add tests for infinity, doubling and cancellation branches in group arithmetic

Three group helpers (batch affine conversion, variable-time add with zinv, variable-time doubling) have branches that no test executes. Deleting those branches passes every shipped test, including the VERIFY builds. Add direct and exhaustive tests that cover them.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Adds batch-conversion tests (empty, all-infinity, mixed), add_zinv_var edge-case tests (P+P, P+(-P), O+P, P+O, O+O), and canonical-infinity assertions for double_var with and without the ratio output. | [FND-263987](https://shrincs.review/findings/FND-263987/) · [FND-282144](https://shrincs.review/findings/FND-282144/) · [FND-296264](https://shrincs.review/findings/FND-296264/) |
| `p521/src/tests_exhaustive_order_impl.h` | Runs p521_gej_add_zinv_var over every (i, j) pair of the small-order subgroup, with both unit and scaled inverse-Z inputs. | [FND-282144](https://shrincs.review/findings/FND-282144/) |