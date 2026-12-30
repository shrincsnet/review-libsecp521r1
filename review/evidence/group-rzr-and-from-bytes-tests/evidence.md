# Recorded evidence — Test rzr handling and p521_ge_from_bytes failure behaviour in group tests

Question: Should group tests assert rzr on P + (-P), exercise non-NULL rzr in p521_gej_add_var, and check failure resets in p521_ge_from_bytes?

## FND-249651 — Group tests ignore rzr on P + (-P) and never pass non-NULL rzr to p521_gej_add_var

- Severity: **informational** · Reviews: 3
- Full record: [FND-249651](https://shrincs.review/findings/FND-249651/)

In libsecp521r1, tests.c:635 passes a stale nonzero rzr into p521_gej_add_ge_var for P + (-P) without asserting rzr == 0, leaving group_impl.h:659 mutation-blind, and all 10 p521_gej_add_var calls pass NULL, leaving all four add_var rzr branches untested.

### What is happening

This concerns `libsecp521r1`, not SHRINCS itself. At `p521/src/tests.c`, lines 632 to 637, the `P + (-P)` test passes `&rzr` to `p521_gej_add_ge_var` while `rzr` still holds the nonzero value from `P + P` (line 622), then checks only infinity and ignores `rzr`. Deleting or changing `group_impl.h` line 659 still passes every debug check and test. Moreover, every `p521_gej_add_var` call in the tree passes `NULL`, leaving all four `add_var` `rzr` paths and `add_ge_var`'s `b->infinity` `rzr` path untested, while `p521/src/group.h` omits the `rzr` contract.

### Why it matters

Current production code is unaffected because the sole production `rzr` caller builds small odd-multiple tables on prime-order P-521 where `a == -b` cannot occur. However, regressions in these `rzr` paths would silently corrupt future callers without failing any test.

## FND-256332 — run_group_tests misses p521_ge_from_bytes infinity-reset and non-canonical y checks

- Severity: **informational** · Reviews: 3
- Full record: [FND-256332](https://shrincs.review/findings/FND-256332/)

In rbitcoin-org/libsecp521r1, the only negative tests for p521_ge_from_bytes and p521_ge_from_bytes_ext reuse a point already at infinity without checking coordinate zeroing and only feed non-canonical x with canonical y, leaving both the failure infinity-reset and y >= p rejection unguarded.

### What is happening

This is a test-coverage gap in `rbitcoin-org/libsecp521r1`, not SHRINCS. The negative tests at `p521/src/tests.c` lines 511-520 miss two failure-path requirements:

1. Lines 511-513 already set `p1.infinity = 1` before lines 519-520 test failing inputs on `p1` and assert only `== 0 && p1.infinity == 1` without checking zeroed coordinates. Deleting `p521_ge_set_infinity(r)` at `group_impl.h` line 883 still passes every test.
2. Lines 516-518 test only `x = p` with canonical `y = 2^520 - 1`, never `y >= p`. Dropping `|| !ok_y` at `group_impl.h` line 882 still passes every test.

### Why it matters

Neither decoder has production callers today, so there is no current runtime defect, but regressions dropping either guard pass all release and verification tests.
