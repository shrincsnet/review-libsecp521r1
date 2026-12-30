# Recorded evidence — Add field tests that actually exercise high-magnitude carry paths and sqr(2^520)

Question: Should the field tests include operands that really reach the fold-carry maximum, a full nine-limb carry cascade, and squaring of 2^520?

## FND-174451 — Pinned field tests never feed a non-zero-residue magnitude-8 operand attaining fold carry 4096

- Severity: **informational** · Reviews: 3
- Full record: [FND-174451](https://shrincs.review/findings/FND-174451/)

Pinned libsecp521r1 tests feed the 9x58 mul/sqr kernels at magnitude 8 only via get_bounds(8) = 16p: all limbs at the ceiling, zero residue, fold carry 4095. The admissible a0 = 16M-1 operand (16p-1, residue p-1) attains the proven maximum 4096 and is never constructed. Coverage gap only.

### What is happening

`p521_fe_get_bounds(&b8, 8)` sets every limb to its magnitude-8 ceiling (`field_9x58_impl.h` L35-41), which is exactly 16p, residue zero. Its final fold carry is 4095. The operand that attains the proven maximum 4096 has `a0 = 16M-1` and the remaining limbs at their ceilings, value 16p-1 with residue p-1; no pinned test constructs that limb pattern.

### Why it matters

Informational coverage gap only: outputs stay inside the magnitude-1 bound 2M, and the 4096 bound is already proven in the prior field-mul records on this target. What is missing is a test that observes the maximum fold carry on a non-zero residue, so an error in the top carry case could pass the pinned vectors.

## FND-143818 — Four multiples of the modulus are tested, and the worst-case block is vacuous because every bound is one

- Severity: **informational** · Reviews: 2
- Full record: [FND-143818](https://shrincs.review/findings/FND-143818/)

Only the first, sixteenth, thirty-second and sixty-fourth multiples are ever built. The bounds helper returns twice its argument times the all-ones pattern, which is the modulus, so every bound it produces is congruent to zero and two sub-tests of the worst-case block compare zero with zero.

### What is happening

Four multiples are built, and no test checks the magnitude.

The first appears twice, from all-ones bytes and by arithmetic. The sixteenth, thirty-second and
sixty-fourth come from the bounds helper, which fills every limb with twice its argument times the
limb mask. Those masks sum to the all-ones pattern, and that pattern is the modulus, so the helper
returns twice its argument times the modulus. Every bound it produces is congruent to zero.

That has a consequence the suite acknowledges in only one comment. In the block announcing a
worst-case magnitude stress test, two of the three parts compare values that are all congruent to
zero, so they hold whatever the carry logic does.

### Why it matters

The arithmetic is right. What is wrong is what the block appears to check.

## FND-118755 — Field p-1 plus one test triggers no inter-limb carry cascade

- Severity: **informational** · Reviews: 3
- Full record: [FND-118755](https://shrincs.review/findings/FND-118755/)

In libsecp521r1, the p-1 plus one test at p521/src/tests.c:109-112 decodes p-1 to {M-1, M x7, TOPM} and increments n[0] to M. No limb overflows 58 bits, so all carry shifts stay zero and no nine-limb cascade runs; separately, p+1 reduces to 1 mod p, not 0.

### What is happening

In the nine-limb 58-bit representation, p minus one has its lowest limb one below the maximum and its remaining limbs already at their maximums. Adding one only raises the lowest limb to the 58-bit maximum without overflowing, so every carry shift is zero and no multi-limb cascade occurs. Additionally, p plus one equals two to the 521, which reduces to one modulo p rather than zero, so the suggested follow-up oracle would fail on correct code.

### Why it matters

The field implementation itself is not broken, but relying on this test leaves nine-limb carry propagation untested at representation boundaries, and implementing the proposed zero oracle for p plus one would fail against valid arithmetic.

## FND-118608 — libsecp521r1 field test vector 3 squares a=2, leaving sqr(2^520) uncovered

- Severity: **informational** · Reviews: 4
- Full record: [FND-118608](https://shrincs.review/findings/FND-118608/)

In libsecp521r1, run_field_tests vector 3 sets a=2 and b=2^520, but p521/src/tests.c:82-84 only calls p521_fe_sqr on a (yielding 4), never on b. Direct field-test coverage of sqr(2^520) does not exist in p521_fe_vecs, contradicting the prior coverage claim.

### What is happening

In the field test suite, the vector containing two to the power of 520 assigns two to the first operand and two to the power of 520 to the second operand. While the test loop multiplies both operands together, the squaring check only squares the first operand, producing four instead of the square of two to the power of 520. None of the sixteen field test vectors place two to the power of 520 in the first operand, so direct squaring coverage is missing.

### Why it matters

No arithmetic bug was found, so runtime security is unaffected. However, relying on an inaccurate coverage map hides a direct unit-test gap for a high-bit boundary input in field squaring.
