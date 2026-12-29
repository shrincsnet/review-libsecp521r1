# Recorded evidence — Add VERIFY bounds and regression tests for SafeGCD normalizers and Jacobi

Question: Should the SafeGCD normalizers and p521_jacobi64_maybe_var assert and test the exact limb and eta bounds they rely on?

## FND-299533 — Exact signed-limit bound of both SafeGCD normalizers is unrecorded and untested

- Severity: **informational** · Reviews: 3
- Full record: [FND-299533](https://shrincs.review/findings/FND-299533/)

No file records or asserts that either SafeGCD carry loop lands exactly on the signed limits with zero margin. Prior analysis derives the arithmetic, but source, docs, tests, and build scripts omit the bound; removing or widening the entry check passes all existing tests.

### What is happening

This is not about the SHRINCS scheme itself but about one implementation. In both backends the carry loop's worst case is exactly two times the limb mask plus one, the signed maximum, and the negative case is exactly the signed minimum; the zero margin is recorded nowhere. No comment, assertion, test, or build script derives or checks it.

### Why it matters

Today callers keep entry limbs within the mask, so no overflow occurs. The exactness relies on three unstated facts: the entry limb bound, modulus low limbs equal to the mask, and one conditional addition before the loop. No existing test builds the extreme witness or inspects intermediate sums; deleting or widening the entry check by one unit passes, though inverse values do catch arithmetic edits that change outputs.

## FND-234311 — p521_jacobi64_maybe_var ORs signed62 limbs without M62 bound and negates Jacobi on v[0] at or above 2^62

- Severity: **low** · Reviews: 4
- Full record: [FND-234311](https://shrincs.review/findings/FND-234311/)

p521_jacobi64_maybe_var checks only g.v[j] >= 0, not <= M62, and line 647 ORs g.v[0] with g.v[1] << 62. Input {0x6000000000000000, 1, 0...} (5*2^61 < p) passes every VERIFY check and returns -1 instead of +1; the sole in-tree caller p521_fe_to_signed62 masks all limbs.

### What is happening

This issue is not about SHRINCS itself; it is about rbitcoin-org/libsecp521r1. At modinv64_impl.h, line 647, the function combines the bottom two limbs with bitwise OR after shifting the second limb left by 62 bits. When the lowest limb is at least 2^62 while the total value remains valid and below the modulus, bit 62 collides instead of carrying into bit 63. The step routine then receives the wrong low 64-bit value while the multi-limb updates proceed on the true integer, silently returning the negated Jacobi symbol with no assertion failure.

### Why it matters

The sole in-tree caller converts inputs via p521_fe_to_signed62, which masks the low eight limbs to 62 bits and shifts the top limb down to at most 25 bits, so no current caller triggers this. A future internal caller following the comment alone can silently get the wrong sign even in debug builds.

## FND-288941 — P-521 Jacobi posdivsteps lacks eta VERIFY bound and budget test

- Severity: **informational** · Reviews: 3
- Full record: [FND-288941](https://shrincs.review/findings/FND-288941/)

No. tests.c only compares is_square_var with sqrt, so the square-root fallback masks changes to P521_JACOBI64_ITERATIONS; forcing the budget to 0 or 1 still passes all core tests, and posdivsteps has no eta VERIFY_CHECK like its sibling.

### What is happening

This concerns libsecp521r1, not SHRINCS itself. One 62-step helper enforces the eta invariant and the other omits it. No test checks eta or the chunk budget: p521/src/tests.c only compares p521_fe_is_square_var with p521_fe_sqrt (lines 98, 130, 201-203, 500), and the field caller falls back to p521_fe_sqrt on a zero Jacobi return (p521/src/field_9x58_impl.h, lines 435-440).

### Why it matters

The comment at lines 612-614 requires a VERIFY cutoff near the median so the fallback path is regularly exercised during testing; no test checks that. Setting P521_JACOBI64_ITERATIONS to zero or one still passes every core arithmetic test because the square-root fallback gives the right answer. Callers bound eta through the loop counter, so release behaviour is correct today.
