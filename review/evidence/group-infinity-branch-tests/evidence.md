# Recorded evidence — Add tests for infinity, doubling and cancellation branches in group arithmetic

Question: Should the group-arithmetic helpers that currently run only on finite, distinct points get direct tests for their infinity, doubling and cancellation branches?

## FND-263987 — No shipped test exercises p521_ge_set_all_gej_var with infinity points or empty batches

- Severity: **informational** · Reviews: 3
- Full record: [FND-263987](https://shrincs.review/findings/FND-263987/)

p521_ge_set_all_gej_var (group_impl.h:190-241) has zero direct test calls and every indirect caller passes non-empty all-finite batches; deleting its empty-batch guard (L207) or any infinity skip (L196-197, L213, L223) passes every shipped test including -DVERIFY.

### What is happening

This issue is not about SHRINCS itself; it is about rbitcoin-org/libsecp521r1. No shipped test calls p521_ge_set_all_gej_var directly, and all three indirect callers reached during testing (Silent Payments label batching, exhaustive-order generator table setup, and exhaustive-order odd-multiples tables) supply only non-empty, all-finite arrays. All four infinity and empty-batch branches never run in any test or fuzz target.

### Why it matters

Deleting any of those four guards passes every shipped test, including verification builds. Dropping line 207 causes an out-of-bounds read on empty or all-infinity arrays. Dropping lines 196-197 or 213 corrupts finite outputs to zero (and leaves infinity fields unwritten or triggers an assertion). Dropping line 223 aborts verification builds or clears the infinity flag. Because current callers pass non-empty finite batches, this is a test-coverage gap.

## FND-282144 — No shipped test exercises p521_gej_add_zinv_var infinity, doubling, or cancellation branches

- Severity: **informational** · Reviews: 3
- Full record: [FND-282144](https://shrincs.review/findings/FND-282144/)

In libsecp521r1, p521_gej_add_zinv_var has one repository call site (p521/src/tests.c:613), which passes only distinct finite points, leaving all four infinity, doubling, and cancellation branches in group_impl.h:693-723 unexecuted across every test suite.

### What is happening

This concerns `libsecp521r1`, not SHRINCS itself. Across `p521/`, `p521_gej_add_zinv_var` has zero production callers and one test call (`p521/src/tests.c` line 613). That loop adds `(2^(iter+1) - 1) * G` and `(2^(iter+2) - 1) * G` for 128 iterations, always finite and distinct. The edge-case checks at lines 617 to 642 and both exhaustive test suites omit `p521_gej_add_zinv_var`. Deleting or swapping any of its four special-case branches passes all release and `VERIFY` tests while breaking `O + P`, `P + O`, `P + P`, or `P + (-P)`.

### Why it matters

Live API calls are unaffected because `p521_gej_add_zinv_var` has no production callers yet. However, regressions in its infinity, doubling, or cancellation paths — or any future caller adopting it — would go undetected by every shipped test.

## FND-296264 — Shipped tests omit variable-time doubling infinity assertions

- Severity: **informational** · Reviews: 3
- Full record: [FND-296264](https://shrincs.review/findings/FND-296264/)

No fixed published vector exists. The exhaustive test doubles canonical z=0 infinity but checks flag-only group equality; deleting the infinity branch passes every shipped test target in both VERIFY builds, while z=1 inputs and rzr=1 remain unasserted.

### What is happening

This concerns the pinned P-521 library, not the signature scheme. No shipped test asserts the canonical output coordinates or the ratio value on that path. The exhaustive-order test doubles a flagged point whose coordinates are already zero and compares only group equality, which ignores coordinates when both flags are set; no test supplies a flagged point with unit Z or a non-null ratio to this routine.

### Why it matters

Deleting the entire infinity branch leaves every shipped test target passing, while non-null ratio callers receive a stale value and a flagged point with unit Z produces non-canonical coordinates. No current caller was found that depends on either result, so the consequence is undetected regression risk rather than a live failure.
