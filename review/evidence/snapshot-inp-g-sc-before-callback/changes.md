# Changes and sources — Read inp_g_sc before invoking the callback in ecmult_multi_simple_var

The simple path stores the raw `inp_g_sc` pointer and reads it after `cb` returns. The batched path evaluates `inp_g_sc * G` before `cb`. If `cb` mutates memory that `inp_g_sc` points to, the result depends on the scratch size. Copying the scalar first makes the two paths agree.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_impl.h` | Copy the generator scalar into a local before the first callback so the no-scratch path no longer sees callback mutations of inp_g_sc. | [FND-369449](https://shrincs.review/findings/FND-369449/) |
| `p521/src/ecmult.h` | Document that inp_g_sc is read before any callback runs. | [FND-369449](https://shrincs.review/findings/FND-369449/) |
| `p521/src/tests_exhaustive.c` | Add a test where the callback zeroes the memory behind inp_g_sc and check that the no-scratch and batched paths both match the reference. | [FND-369449](https://shrincs.review/findings/FND-369449/) |