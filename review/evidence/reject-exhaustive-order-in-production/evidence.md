# Recorded evidence — Fail the build when EXHAUSTIVE_TEST_ORDER is set outside the test runner

Question: Should production builds and the table generator reject EXHAUSTIVE_TEST_ORDER?

## FND-126640 — Production P-521 builds allow EXHAUSTIVE_TEST_ORDER and zeroed tables

- Severity: **low** · Reviews: 2
- Full record: [FND-126640](https://shrincs.review/findings/FND-126640/)

Neither libsecp521r1 sources nor precompute_ecmult.c reject EXHAUSTIVE_TEST_ORDER. Setting 7, 17, or 61 builds libsecp521r1.a on synthetic small-order off-curve groups with zeroed tables while selftest passes, and precompute_ecmult emits 100% off-curve points into #else.

### What is happening

Nothing prevents the exhaustive-test macro from being defined during a production build or table regeneration. Setting it to seven, seventeen, or sixty-one switches the curve constant and generator to tiny synthetic groups off NIST P-521. The self-test still passes because it compares the swapped generator against the swapped constant, while context setup never fills the mutable test-mode lookup tables, leaving them zeroed. Separately, the table generator lacks any guard rejecting the macro and writes synthetic off-curve points into the production branch.

### Why it matters

If a build pipeline leaks the test flag into compiler options, the archive compiles cleanly and passes its self-test on a trivial subgroup with empty lookup tables. Running the table generator with the macro overwrites the table source with points off NIST P-521, and production builds with window sizes three, four, or five accept those matching array lengths without any warning.
