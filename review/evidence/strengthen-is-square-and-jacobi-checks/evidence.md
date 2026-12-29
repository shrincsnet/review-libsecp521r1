# Recorded evidence — Restore the sqrt cross-check in is_square_var and bound limbs in jacobi32

Question: Should p521_fe_is_square_var's VERIFY wrapper cross-check against p521_fe_sqrt, and should p521_jacobi32_maybe_var assert that every input limb is at most 2^30-1?

## FND-288664 — p521_fe_is_square_var replaces upstream sqrt cross-check with a vacuous boolean check in VERIFY builds

- Severity: **low** · Reviews: 3
- Full record: [FND-288664](https://shrincs.review/findings/FND-288664/)

In p521/src/field_impl.h:328-334, the VERIFY wrapper p521_fe_is_square_var drops upstream's square-root cross-check and asserts only ret == 0 || ret == 1, which is tautologically true on every return path of both backends and misses wrong Jacobi signs.

### What is happening

This issue is not about SHRINCS itself; it is about rbitcoin-org/libsecp521r1. Unlike upstream src/field_impl.h (lines 420-429), which independently computes a square root and asserts agreement, the port wrapper checks only that ret is zero or one. Every backend return path already yields zero or one by construction, so the assertion can never fail even if a Jacobi helper returns the wrong sign or an out-of-range nonzero value.

### Why it matters

No production bug occurs today because both Jacobi helpers return the correct sign and VERIFY checks are omitted in release builds. However, VERIFY builds lose the independent square-root cross-check for this predicate and its two curve-membership callers in group_impl.h (lines 315 and 336).

## FND-158502 — p521_jacobi32_maybe_var silently flips Jacobi sign on non-canonical limbs above 2^30-1

- Severity: **low** · Reviews: 2
- Full record: [FND-158502](https://shrincs.review/findings/FND-158502/)

p521_jacobi32_maybe_var omits the limb upper bound x->v[j] <= M30 in modinv32.h and VERIFY checks, so line 531 ORs bit 30 of g.v[0] with bit 0 of g.v[1]. Input {0x60000000, 1, 0...} (5*2^29 < p) passes all VERIFY checks and returns -1 instead of +1.

### What is happening

This issue is not about SHRINCS itself; it is about rbitcoin-org/libsecp521r1. At modinv32_impl.h, line 531, the function combines the bottom two limbs with bitwise OR after shifting the second limb left by 30 bits. When the lowest limb exceeds 30 bits while the total value remains valid and below the modulus, bit 30 collides instead of carrying into bit 31. The step routine then receives the wrong low 32-bit value while multi-limb updates proceed on the true integer, silently returning the negated Jacobi symbol with no assertion failure.

### Why it matters

The sole in-tree caller converts inputs via p521_fe_to_signed30, which masks every limb to 30 bits, so no current caller triggers this. A future internal caller following the comment alone can silently get the wrong sign even in debug builds.
