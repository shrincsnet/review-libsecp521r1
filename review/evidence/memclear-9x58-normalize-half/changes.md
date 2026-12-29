# Changes and sources — Clear secret limb temporaries in the 9x58 normalize and half routines

field_9x58_impl.h omits memclear in all five normalize and half routines, while field_21x25_impl.h clears them. On Cortex-M0 GCC this leaves 64-84 B of secret limbs on the stack. Bring the 9x58 backend to parity with 21x25.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_9x58_impl.h` | Hold limbs in a local array in normalize, normalize_weak, normalize_var, normalizes_to_zero and half, and wipe it with secp256k1_memclear_explicit before returning (as the 21x25 backend does); normalizes_to_zero_var now delegates to normalizes_to_zero. | [FND-323503](https://shrincs.review/findings/FND-323503/) |