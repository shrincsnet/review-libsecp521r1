# Recorded evidence — Zero volatile secret-derived locals before returning from scalar helpers

Question: Should p521_scalar_half, p521_scalar_cmov and p521_scalar_negate explicitly zero their volatile secret-derived locals (vodd, vflag, vnonzero) before returning?

## FND-165351 — p521_scalar_half leaves volatile secret parity bit vodd uncleared on the stack

- Severity: **low** · Reviews: 3
- Full record: [FND-165351](https://shrincs.review/findings/FND-165351/)

In rbitcoin-org/libsecp521r1, p521_scalar_half (p521/src/scalar_impl.h:568-587) scrubs t[9] at line 585 but returns without clearing volatile int vodd (line 569), leaving an unblinded 1-bit parity predicate of secret scalar q uncleared at function exit on the p521_ecmult_const path.

### What is happening

This finding concerns the P-521 library `rbitcoin-org/libsecp521r1`, not SHRINCS. Line 569 of `p521/src/scalar_impl.h` copies the low bit of the input scalar into `volatile int vodd`. Line 585 wipes `t`, yet `p521_scalar_half` returns at line 587 without clearing `vodd`. Because `vodd` is `volatile`, optimizers cannot elide its write and standard compilers materialize it in stack memory. When `p521_ecmult_const` calls `p521_scalar_half` on the unblinded shifted secret scalar `s = (q + k_off) mod n` (line 97), `vodd` stores a deterministic 1-bit parity predicate of `q` that neither function explicitly clears.

### Why it matters

Only as a narrow defense-in-depth scrubbing omission. One parity bit does not recover a 521-bit key, observing it requires a separate stale-stack read, and the loop at lines 100–114 may overwrite the slot on some builds. Still, `p521_scalar_half` explicitly scrubs `t` without clearing `vodd`, leaving an unblinded secret bit behind at exit.

## FND-171642 — p521_scalar_cmov and p521_scalar_negate leave volatile secret flags uncleared on stack

- Severity: **low** · Reviews: 3
- Full record: [FND-171642](https://shrincs.review/findings/FND-171642/)

At libsecp521r1 5576d1da, p521_scalar_cmov (scalar_impl.h:555-566) and p521_scalar_negate (L523-535) store secret predicates in volatile vflag and vnonzero without clearing them, leaving unscrubbed stack slots across secret paths.

### What is happening

This finding concerns the external P-521 library `libsecp521r1`, not SHRINCS. Two constant-time scalar helpers in `p521/src/scalar_impl.h` leave their own `volatile int` predicate locals uncleared:

- `p521_scalar_cmov` (lines 555–566) stores its selection bit in `volatile int vflag = flag;` (line 557) and returns without clearing it.
- `p521_scalar_negate` (lines 523–535) stores `!p521_scalar_is_zero(a)` in `volatile int vnonzero` (line 524) and returns without clearing it.

Because both locals are `volatile`, ISO C requires a memory store even under optimization, and caller-side clears do not touch these callee slots. Both helpers receive secret-derived predicates distinct from the public return value—including the blinding zero-check in `p521_ecmult_gen_blind`, `z != 0` and pre-point-check flags in `secp521r1_adaptor_extract`, and per-key validity in secret-key tweaks and adaptor completion.

### Why it matters

Impact is low (defence-in-depth). Each slot holds one secret-derived bit, and reading stale stack memory requires a separate disclosure bug, yet leaving forced `volatile` stores unwiped breaks the library's stated scrubbing hygiene.
