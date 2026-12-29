# Changes and sources — Use constant-time multiplication and inversion for secret tweaks in Silent Payments and keypair tweaking

Silent Payments declassifies the secret output tweak t_k, then reaches variable-time inversion through p521_eckey_pubkey_tweak_add and p521_ge_set_all_gej_var. The keypair_tweak_add static-context fallback does the same. The PR switches these secret paths to p521_ecmult_gen and the constant-time p521_ge_set_gej / p521_fe_inv, and removes the unnecessary declassification.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/silentpayments/main_impl.h` | Sender computes t_k*G with ecmult_gen and converts with constant-time ge_set_gej, no longer declassifying t_k; label candidates use ge_set_gej instead of the variable-time batch inversion; the scan path declassifies t_k locally since it still uses variable-time tweak_add. | [FND-119191](https://shrincs.review/findings/FND-119191/) · [FND-140960](https://shrincs.review/findings/FND-140960/) |