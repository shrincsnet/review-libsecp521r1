# Changes and sources — Clear leftover secret temporaries in field set_bytes_mod and conditional-move helpers

set_bytes_mod leaves the local hi uncleared in both field backends. p521_fe_impl_cmov and p521_fe_storage_cmov leave the volatile secret selection flag vflag on the stack. Clearing them with the existing memclear helper and a final vflag = 0 closes these gaps cheaply.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_9x58_impl.h` | Clear the local hi in set_bytes_mod and zero the volatile vflag at the end of both cmov helpers. | [FND-121381](https://shrincs.review/findings/FND-121381/) · [FND-169900](https://shrincs.review/findings/FND-169900/) |
| `p521/src/field_21x25_impl.h` | Same fixes for the 32-bit backend: clear hi in set_bytes_mod and zero vflag in both cmov helpers. | [FND-121381](https://shrincs.review/findings/FND-121381/) · [FND-169900](https://shrincs.review/findings/FND-169900/) |
| `p521/README.md` | Say that named temporaries are cleared but compiler-made register or stack copies are not guaranteed to be. | [FND-121381](https://shrincs.review/findings/FND-121381/) |