# Recorded evidence — Clear leftover secret temporaries in field set_bytes_mod and conditional-move helpers

Question: Should p521_fe_impl_set_bytes_mod clear its local hi value and the cmov helpers clear their volatile vflag, so they match the README claim that secret temporaries are wiped?

## FND-121381 — p521_fe_impl_set_bytes_mod leaves local hi unwiped in both field backends

- Severity: **low** · Reviews: 3
- Full record: [FND-121381](https://shrincs.review/findings/FND-121381/)

In libsecp521r1 at 5576d1da, both 9x58 and 21x25 p521_fe_impl_set_bytes_mod leave local hi (= a[0] >> 1) uncleared, though p521/README.md:74-75 promises secret temporaries are wiped. -O0 gcc/clang leaves hi in a dead stack slot; gcc -O3 and clang -O1..-Os leave raw w words in caller-saved registers.

### What is happening

This is not about SHRINCS; it is about the libsecp521r1 field parser. In the 9x58 field, `p521_fe_impl_set_bytes_mod` in `p521/src/field_9x58_impl.h` (lines 252-260) copies 66 bytes into `w[9]`, forms `hi = w[8] >> 9`, writes the result into `r`, and clears only `w`; the local `hi` is never cleared. In the 21x25 field, `p521_fe_impl_set_bytes_mod` in `p521/src/field_21x25_impl.h` (lines 185-189) has the same `hi` local and no clear. On a zeroed stack at gcc or clang -O0, the top seven bits of the first byte remain in a dead stack slot after return. Optimized gcc -O3 and clang -O1..-Os builds also leave raw words of `w` in caller-saved registers at return.

### Why it matters

Only as defence in depth. Reading old stack memory or caller-saved registers needs a separate disclosure capability, and no key is recovered here. It is above informational because the library promises the wipe, sibling code clears `w` in the same function, and clearing the caller's copy of the input cannot remove the callee's `hi` or register copies.

## FND-169900 — p521_fe_impl_cmov and p521_fe_storage_cmov leave volatile secret flag vflag uncleared on stack

- Severity: **low** · Reviews: 3
- Full record: [FND-169900](https://shrincs.review/findings/FND-169900/)

p521_fe_impl_cmov and p521_fe_storage_cmov (p521/src/field_9x58_impl.h:339-370) store secret selection flags in volatile int vflag without clearing them, leaving unblinded window sign and index==15 flags live on stack after tweak_mul (-O3) and pubkey_create (-O2/-O3).

### What is happening

This finding is about the external P-521 elliptic-curve library `libsecp521r1`, not SHRINCS. Because `vflag` is declared `volatile`, compilers must materialize it in stack memory and cannot elide the store, yet neither conditional-move helper clears `vflag` before exiting. When `p521_ecmult_const` selects secret scalar windows via `p521_fe_impl_cmov`, those stack slots retain the final window's sign bit and maximum-index match bit past public API return under GCC `-O3`, and the generator-multiplication path leaves both `p521_fe_storage_cmov` and `p521_fe_impl_cmov` flag slots uncleared at `-O2` and `-O3`.

### Why it matters

On its own, leaving one or two selection bits on stale stack memory does not recover a secret key and requires a separate stack-disclosure or crash-dump bug to read. It is a concrete defense-in-depth omission that contradicts the library's explicit stack-scrubbing policy for secret temporaries.
