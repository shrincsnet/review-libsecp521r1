# Recorded evidence — Cover ecmult infinity, Antipa fallback, and split-generator edge cases in tests

Question: Should the ecmult tests exercise infinity bases, Antipa fallbacks, simultaneous split-G digits and the full 261-bit generator table?

## FND-265142 — No shipped test exercises p521_ecmult_const with an infinity base point

- Severity: **informational** · Reviews: 3
- Full record: [FND-265142](https://shrincs.review/findings/FND-265142/)

In libsecp521r1, none of the 11 call sites of p521_ecmult_const (7 test, 4 production) ever pass a->infinity == 1; tests_exhaustive_order_impl.h:163 skips group[0] despite its comment, leaving ecmult_const_impl.h:72-75 mutation-blind.

### What is happening

This concerns `libsecp521r1`, not SHRINCS itself. Across all eleven repository calls to `p521_ecmult_const`, no test or production caller passes an infinity base point. The five calls in `tests_exhaustive.c` pass the generator or an affine `x = 0` point, `ctime_tests.c` passes the generator, and `tests_exhaustive_order_impl.h` line 163 loops from `p = 1`, skipping `group[0]` (infinity). Removing lines 72 to 75 passes every shipped test in release and `VERIFY` builds, though an infinity base point would then abort under `VERIFY` or return an invalid finite `(0, 0, 1)` point in full-order release builds.

### Why it matters

All four current production callers enforce a finite base point beforehand, so live API calls are unaffected. However, a regression in the infinity guard or a future caller passing infinity would go undetected by every test suite.

## FND-122260 — No test executes p521_ecmult_verify_antipa Co-Z fallbacks or infinity-point paths

- Severity: **informational** · Reviews: 3
- Full record: [FND-122260](https://shrincs.review/findings/FND-122260/)

Tests cover u_neg in {0,1} and zero scalars in p521_ecmult_verify_antipa (ecmult_impl.h:385-489), but never pass infinity points with non-zero scalars and never trigger coz_ok_R == 0 (L436-443) or coz_ok_P == 0 (L449-456) because 2*n - 1 < order on every test curve.

### What is happening

This is about the `libsecp521r1` test suite for `p521_ecmult_verify_antipa`, not the SHRINCS scheme itself. Existing tests cover `u_neg` in `{0, 1}` and zero scalars, but no test ever passes `R->infinity == 1` or `P->infinity == 1` with a non-zero scalar, no test passes `R == P` with non-zero scalars, and no test triggers either Co-Z fallback branch (`coz_ok_R == 0` at lines 436-443 or `coz_ok_P == 0` at lines 449-456).

### Why it matters

There is no runtime bug today because the fallback paths call the standard odd-multiples helper and valid prime-order P-521 points do not trigger Co-Z collisions. However, both fallback blocks and the infinity-point checks with non-zero scalars have zero test execution, so regressions there would go undetected by CI.

## FND-241425 — No libsecp521r1 test exercises both split-G halves active in the same p521_ecmult iteration

- Severity: **informational** · Reviews: 4
- Full record: [FND-241425](https://shrincs.review/findings/FND-241425/)

In libsecp521r1, no test triggers both wnaf_ng0[i] and wnaf_ng1[i] nonzero at the same bit i in p521_ecmult. The sole full-width split-G test scalar n - 12345 yields disjoint nonzero positions across all WINDOW_G 2..24, leaving an else-if mutation at L248 undetected.

### What is happening

This finding concerns `libsecp521r1`, not SHRINCS itself. No test executes both split-G `if` blocks in the same `p521_ecmult` iteration `i`. Under `EXHAUSTIVE_TEST_ORDER`, split-G is compiled out. In full-order builds, `p521/src/tests_exhaustive.c` reaches split-G only for scalars `1..64` (where `w1` is zero) and `g_sc = n - 12345` in `test_ecmult_multi_scratch`. Because the top 260 bits of the P-521 order `n` are all ones, `w1 = 2^260 - 1` has nonzero wNAF digits only at positions `0` and `260`, while even `w0` has zero digits at `0` and `260` for every valid `WINDOW_G` from `2` to `24`.

### Why it matters

Yes for test coverage. Mutating `p521/src/ecmult_impl.h` line 248 from `if` to `else if` silently drops upper-half additions on colliding positions, yet every test still passes for every `WINDOW_G`. Also, `p521_ecmult` itself never reads `p521_pre_g_261` past index `0` during testing (unlike `p521_ecmult_verify_antipa`).

## FND-289153 — Antipa w == 0 with nonzero v and u is untested; only zero-scalar test sets v = u = w = 0

- Severity: **informational** · Reviews: 3
- Full record: [FND-289153](https://shrincs.review/findings/FND-289153/)

At the pin, no full-order test sends z == 0 with e != 0 into p521_schnorr_verify_equation, and the only direct w == 0 Antipa call (tests_exhaustive.c:217) also zeroes v and u. Exhaustive-order z == 0 cases compile out Antipa, leaving the mixed w == 0 path untested.

### What is happening

No shipped test drives the full-order Antipa branch with e != 0 and z == 0. Exhaustive-order z == 0 cases (tests_exhaustive_order_impl.h lines 341-365) compile Antipa out and take the fallback. The only direct w == 0 Antipa call, tests_exhaustive.c line 217, also sets v = u = 0; it never checks that v and u accumulate when only the generator term is zero.

### Why it matters

A regression treating w == 0 as an all-zero multiply, or dropping the v and u contributions when w is zero, would return infinity and reject valid zero-z pre-signatures while passing every shipped test. The arithmetic today is correct, so this is an informational coverage gap with no current runtime effect.

## FND-297285 — Tests miss the last three entries of the 261-bit generator table

- Severity: **informational** · Reviews: 3
- Full record: [FND-297285](https://shrincs.review/findings/FND-297285/)

At window 13, test_verify.c reaches digit +/-4095 and reads p521_pre_g[2047] eight times, but p521_pre_g_261 tests reach only +/-4089 (index 2044). Its last three entries (2045-2047) are never read by test_verify.c, test_exhaustive.c, exhaustive-order builds, or the 4000-input fuzz run.

### What is happening

This is a test-coverage issue in the cited implementation, not a scheme issue. For p521_pre_g the answer is yes: p521/src/test_verify.c reaches digit +/-4095 and reads index 2047 eight times, including in its ECDSA and Roasbeef vector sections. For p521_pre_g_261 the answer is no: the largest observed digit is +/-4089, index 2044, and the final three entries (indices 2045-2047) are never read by any checked-in test or fuzz run.

### Why it matters

Nothing in the cited source requires tests to exercise those three entries, so the consequence is a coverage gap rather than a current computation error. A regenerated p521_pre_g_261 whose last three entries are zeroed or truncated, or a lookup error confined to those entries, would still pass all checked-in tests; no existing input reads them, so the verification outcome would be unchanged.

## FND-184520 — Antipa verification comment says <=261 doublings but loop makes 262 calls

- Severity: **informational** · Reviews: 3
- Full record: [FND-184520](https://shrincs.review/findings/FND-184520/)

p521/src/ecmult.h line 17 says p521_ecmult_verify_antipa uses <=261 doublings, but p521/src/ecmult_impl.h line 381 and p521/src/p521_impl.h line 856 say <=262. For reachable w=2^261-1 the loop calls p521_gej_double_var 262 times: one on infinity, 261 finite-point doublings.

### What is happening

This is about the libsecp521r1 implementation, not the SHRINCS scheme itself. The comments disagree: p521/src/ecmult_impl.h, line 381 and p521/src/p521_impl.h, line 856 state <= 262 doublings. For valid scalar w = 2^261 - 1, the split gives w0 = 2^261 - 1 and w1 = 0; the signed wNAF recoder at p521/src/ecmult_impl.h, lines 134-169 returns last_set_bit + 1 = 262, with a carry digit at bit 261. The loop at lines 468-488 calls p521_gej_double_var 262 times. The first call acts on the point at infinity and returns before field arithmetic (p521/src/group_impl.h, lines 506-515), so 261 calls double a finite point and one performs no doubling. The two statements use different counts.

### Why it matters

The computation is correct: the 265-entry buffer holds the bit-261 digit, and p521/src/curves/secp521r1.h, lines 68-69 leaves three entries of headroom, so severity is informational. Readers relying on p521/src/ecmult.h, line 17 cannot tell whether 261 or 262 is the loop bound, and the header disagrees with the implementation cost comment.
