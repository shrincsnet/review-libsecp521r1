# Recorded evidence — Cover HD zero-child rejection and the Schnorr verify fallback in exhaustive-order tests

Question: Should the small-order exhaustive test driver exercise HD derivation and p521_schnorr_verify_equation rejection paths?

## FND-142923 — The zero-child rejection is reachable under a small order and is never called there

- Severity: **informational** · Reviews: 3
- Full record: [FND-142923](https://shrincs.review/findings/FND-142923/)

At a small order the reduction lands in a range of seven to sixty-one, so the rejection fires once in seven derivations rather than once in 2^521. But the small-order build enables the module and calls nothing from it. The branch is uncovered in both builds, for opposite reasons.

### What is happening

It could. The module carries no conditional compilation on the order, and the small-order scalar
supplies the very reduction the derivation calls, taking it modulo the order. So the tweak lands in a
range of seven, seventeen or sixty-one values, and the sum is zero whenever the tweak is the parent's
negation: about one derivation in seven at the smallest order.

Nothing reaches it, though. The small-order driver enables this module and seven others, then runs a
single routine belonging to none of them. The derivation is exercised only by the fixed-vector test,
which runs at the real order and asserts success on each of its three calls.

So the branch is uncovered in both builds, for opposite reasons: unreachable where it is called,
uncalled where it is reachable.

### Why it matters

Not as a defect. The rejection is correct and production is unaffected. It matters as a gap that is
one call away from being closed.

## FND-262717 — No full-order test runs p521_schnorr_verify_equation fallback, and no build tests its rejection paths

- Severity: **informational** · Reviews: 4
- Full record: [FND-262717](https://shrincs.review/findings/FND-262717/)

In libsecp521r1, the p521_schnorr_verify_equation fallback (p521_impl.h:878-891) receives strictly public inputs, but zero full-order tests ever execute it, and neither full-order nor exhaustive-order tests ever exercise its infinity or inequality rejection returns.

### What is happening

This finding concerns the external NIST P-521 library rather than SHRINCS itself: while the fallback receives strictly public inputs, no full-order test ever executes lines 878-891, and no test in any build exercises its rejection returns or entry infinity guard. No test calls `p521_schnorr_verify_equation` directly. Full-order suites enter through wrappers whose nonzero challenges always exit at line 873. Exhaustive-order tests compile out Antipa but only assert acceptance on valid signatures.

### Why it matters

The fallback logic is sound today, so no active forgery exists. However, every full-order and exhaustive-order test binary still passes if line 887 or line 890 is mutated to return one, or if the full-order `e == 0` split-generator dispatch breaks.
