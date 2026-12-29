# Changes and sources — Build 9x58 cmov and storage_cmov flag masks without a compare on the flag

On msp430-elf-gcc 9.3.1.11 and or1k-elf-gcc 13.2.0, the 64-bit mask built from the volatile flag in the 9x58 cmov and storage_cmov compiles to 2-11 secret-dependent branches. Rewriting the mask as `(uint64_t)0 - (uint64_t)(vflag & 1)`, or from 16-bit pieces as p521_u64_addc does in scalar_impl.h, removes the compare.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_9x58_impl.h` | p521_fe_impl_cmov now computes mask1 as 0 - (vflag & 1) and mask0 as its complement, removing the 64-bit add that 16/32-bit compilers lowered to branches. | [FND-286274](https://shrincs.review/findings/FND-286274/) · [FND-288042](https://shrincs.review/findings/FND-288042/) |
| `p521/src/field_9x58_impl.h` | p521_fe_storage_cmov uses the same negation-based masks so the comb table scan has no compare on the secret flag. | [FND-282925](https://shrincs.review/findings/FND-282925/) · [FND-287390](https://shrincs.review/findings/FND-287390/) |