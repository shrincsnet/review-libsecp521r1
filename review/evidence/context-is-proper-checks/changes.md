# Changes and sources — Check context_is_proper across context lifecycle and randomize APIs

p521_impl.h compares ctx against secp521r1_context_static instead of checking that the ecmult_gen context is built. As a result, randomize silently succeeds on unbuilt contexts, clone propagates an unbuilt state, and destroy can call free() on a non-heap buffer. Add a context_is_proper helper as in upstream secp256k1.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/p521_impl.h` | Added p521_context_is_proper() and used it in clone_size, clone, preallocated_clone, destroy, preallocated_destroy (NULL allowed) and randomize so unbuilt contexts are rejected rather than silently accepted, copied or freed. | [FND-108216](https://shrincs.review/findings/FND-108216/) |