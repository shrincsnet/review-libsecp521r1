# Changes and sources — Add field test guarding the top-limb term of 21x25 normalize

Removing the top-limb term at field_21x25_impl.h L56 still passes make check-tests. Add deterministic cases near 2^500 boundaries that normalize and normalize_var must return unchanged.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Add three deterministic values to run_field_tests that must survive normalize and normalize_var unchanged, so dropping the top-limb check in the 21x25 normalize is caught. | [FND-349006](https://shrincs.review/findings/FND-349006/) |