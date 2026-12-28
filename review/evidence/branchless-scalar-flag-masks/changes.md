# Changes and sources — Remove comparison-derived flags and masks in scalar parse, half, csub and is_zero

Clang on Cortex-M0, PowerPC and SPARC V8 and gcc on MSP430 compile the flag, parity and zero-check expressions in these helpers into conditional jumps on secret data. Replace them with explicit arithmetic masks, and drop the redundant `(int)(hi != 0)` check in p521_scalar_set_b66, as the finding suggests. Add disassembly checks for these functions.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_impl.h` | Add a shift/OR-only helper that expands a single bit into a 64-bit mask, with no compares or multi-word negation. | [FND-277736](https://shrincs.review/findings/FND-277736/) · [FND-280549](https://shrincs.review/findings/FND-280549/) |
| `p521/src/scalar_impl.h` | Use the helper for the parity mask in p521_scalar_half and the condition mask in p521_sc_csub_n. | [FND-277736](https://shrincs.review/findings/FND-277736/) · [FND-280549](https://shrincs.review/findings/FND-280549/) |
| `p521/src/scalar_impl.h` | Compute is_zero as ((x \| -x) >> 31) ^ 1 with a volatile negation so it cannot be folded back to an equality branch. | [FND-147798](https://shrincs.review/findings/FND-147798/) |
| `p521/src/scalar_impl.h` | Drop the redundant hi != 0 term in set_b66 and combine overflow and is_zero bitwise on volatile locals in set_b66_seckey. | [FND-139327](https://shrincs.review/findings/FND-139327/) |