# Changes and sources — Make the overflow test in fe set_bytes_limit branchless on all compilers

On the default 21x25 backend, clang on AVR, Cortex-M0 and PowerPC32 turns the overflow equality terms into data-dependent branches. avr-gcc, sh-elf-gcc and msp430-elf-gcc do the same on the 21x25 and 9x58 backends. Rewrite the predicate as explicit branchless mask arithmetic, with a compiler barrier only where needed, and add a disassembly check.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_21x25_impl.h` | Compute the overflow predicate with a mask-based zero-test helper instead of ==/!= comparisons that some compilers lower to secret-dependent branches. | [FND-298636](https://shrincs.review/findings/FND-298636/) · [FND-148242](https://shrincs.review/findings/FND-148242/) · [FND-273292](https://shrincs.review/findings/FND-273292/) |
| `p521/src/field_9x58_impl.h` | Use the same mask-based zero test on 32-bit halves of the 64-bit limbs for the overflow predicate. | [FND-273292](https://shrincs.review/findings/FND-273292/) |
| `p521/src/ctime_tests.c` | Add boundary checks for p, p-1 and 2^521 so the rewritten predicate is verified at the edge of the range. | [FND-298636](https://shrincs.review/findings/FND-298636/) · [FND-148242](https://shrincs.review/findings/FND-148242/) · [FND-273292](https://shrincs.review/findings/FND-273292/) |