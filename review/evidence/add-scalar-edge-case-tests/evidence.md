# Recorded evidence — Add edge-case tests for scalar helpers

Question: Should the scalar test suites pin the return values and full-width behavior of add, cadd_bit, cond_negate, shr_int, is_zero and is_one?

## FND-120914 — No test exercises p521_sc_csub_n in-place aliasing with cond == 1

- Severity: **informational** · Reviews: 3
- Full record: [FND-120914](https://shrincs.review/findings/FND-120914/)

p521_scalar_cadd_bit (scalar_impl.h:284) is the only caller invoking p521_sc_csub_n with in-place aliasing (r == a). Across all 11 test calls in tests.c and ctime_tests.c, r + 2^bit stays strictly below n so overflow is always 0; in-place cond == 1 reduction is never exercised.

### What is happening

This is a test-coverage gap in `libsecp521r1`. While non-aliasing calls cover both `cond == 0` and `cond == 1`, no test triggers `p521_sc_csub_n` in place (`r == a`) with `cond == 1`. Across all 11 test calls to `p521_scalar_cadd_bit` (`p521/src/tests.c`, `p521/src/ctime_tests.c`), `r + flag * 2^bit` stays below `n`, so `overflow` is always `0`.

### Why it matters

Line 97 loads `a[i]` before line 100 writes `r[i]`, so in-place reduction works today. Because `p521_sc_csub_n(r->d, r->d, 1)` is untested, a future aliasing or wrap-around regression would pass every test undetected.

## FND-121773 — No test probes p521_scalar_is_zero with isolated bits in high/low 32-bit halves

- Severity: **informational** · Reviews: 3
- Full record: [FND-121773](https://shrincs.review/findings/FND-121773/)

p521_scalar_is_zero (scalar_impl.h:486-494) ORs all 9 uint64_t limbs and folds acc into 32 bits via (uint32_t)acc | (uint32_t)(acc >> 32). Every full-order test tests only 0 or dense/low-limb scalars; zero tests probe isolated single bits in high vs low 32-bit halves across d[0..8].

### What is happening

This is a test-coverage gap in `libsecp521r1`. No test in the repository calls `p521_scalar_is_zero` on scalars containing a single isolated bit in the upper 32-bit half (`bits 32..63`) versus the lower 32-bit half (`bits 0..31`) of each limb `d[0..7]`, or an isolated bit in `d[8]` (`bits 512..520`). Every full-order test call passes either exact `0`, dense 521-bit scalars, or small/low-limb scalars.

### Why it matters

The implementation currently ORs all nine limbs and folds both 32-bit halves properly, so there is no runtime flaw today. However, because every non-zero test scalar has non-zero bits in `(uint32_t)acc`, a regression dropping `(uint32_t)(acc >> 32)` at line 492 or stopping the loop before `d[8]` would pass every `p521_scalar_is_zero` check undetected.

## FND-257562 — No full-order test checks p521_scalar_add overflow return value

- Severity: **informational** · Reviews: 3
- Full record: [FND-257562](https://shrincs.review/findings/FND-257562/)

In libsecp521r1, all 32 full-order call sites of 9x64 p521_scalar_add (including all 9 in tests.c and 1 in ctime_tests.c) discard its int overflow return value; only small-order scalar_low_impl.h is checked, leaving scalar_impl.h:266 mutation-blind.

### What is happening

This concerns `libsecp521r1`, not SHRINCS itself. Every full-order call to `p521_scalar_add`—all nine calls in `p521/src/tests.c` (including line 259 over sixteen vectors containing eight non-overflowing and eight overflowing pairs), the call in `p521/src/ctime_tests.c` line 98, and all twenty-two production calls—discards the `int` return value. The sole check at `tests_exhaustive_order_impl.h` lines 109 to 110 compiles only under `EXHAUSTIVE_TEST_ORDER`, which substitutes `scalar_low_impl.h` at `scalar_impl.h` lines 13 to 15 and excludes the nine-word function. While conditional subtraction tests `p521_sc_gte_n` indirectly, replacing `return overflow` at `scalar_impl.h` line 266 with `0`, `1`, or `!overflow` passes every test suite.

### Why it matters

No current production caller reads the return value, so live operations are unaffected. However, a regression in the nine-word return statement at line 266 would silently break any future caller that inspects it without failing any test.

## FND-182461 — No pinned test compares the value or sign written by p521_scalar_cond_negate

- Severity: **informational** · Reviews: 3
- Full record: [FND-182461](https://shrincs.review/findings/FND-182461/)

p521_scalar_cond_negate has one pinned caller, ctime_tests.c L101-102, which discards both r and the return value before L103 overwrites r. tests.c and the exhaustive suites never call it, so neither the 9x64 nor the low-order version is checked against n - r.

### What is happening

No. The function occurs four times in the pinned sources: declared at `p521/src/scalar.h`
L46, defined at `p521/src/scalar_impl.h` L537-544 and `p521/src/scalar_low_impl.h`
L142-149, and called once at `p521/src/ctime_tests.c` L102. That call discards both the
written `r` and the returned sign, and L103 immediately overwrites `r` with
`p521_scalar_half`. `p521/src/tests.c` and both exhaustive test files never call it.

### Why it matters

Coverage gap only: no pinned production path calls the helper at this commit, so there is
no present runtime failure, but a wrong value or a wrong sign in either definition would
pass every pinned test.

## FND-267940 — No shipped test checks p521_scalar_shr_int on upper words or small-order builds

- Severity: **informational** · Reviews: 4
- Full record: [FND-267940](https://shrincs.review/findings/FND-267940/)

Only tests.c:348 functionally checks p521_scalar_shr_int, using a scalar with d[2..8] == 0 and n = 8, while ctime_tests.c:107 never checks values and exhaustive-order tests never call it; dropping loop iterations i = 2..7 and d[8] >>= n passes every shipped test.

### What is happening

This finding concerns the candidate P-521 reference library libsecp521r1 rather than SHRINCS itself. Only p521/src/tests.c, lines 339-353, checks the output of p521_scalar_shr_int, using one scalar (1 + 2^7 + 2^70) whose upper words d[2] through d[8] are zero and one shift count n = 8. In p521/src/ctime_tests.c, lines 106-109, the n = 7 call never checks r or low before overwriting r. No small-order exhaustive test calls p521_scalar_shr_int.

### Why it matters

Today no library function calls p521_scalar_shr_int, so there is no runtime bug. However, every shipped test still passes if loop iterations i = 2 through 7 and r->d[8] >>= n are deleted in scalar_impl.h, or if scalar_low_impl.h ignores r and returns 0, leaving upper-word regressions and shift boundaries n = 1 and n = 15 undetected.

## FND-304631 — No shipped test checks p521_scalar_is_one on a scalar with nonzero upper words

- Severity: **informational** · Reviews: 3
- Full record: [FND-304631](https://shrincs.review/findings/FND-304631/)

Only tests.c:291,311,313,379 and tests_exhaustive_order_impl.h:86,102 call p521_scalar_is_one, always on canonical 1 with d[1..8] zero; truncating the loop at scalar_impl.h:501 to check only d[1] passes every shipped test.

### What is happening

No production file calls `p521_scalar_is_one`. The only callers in the pinned tree are the tests: `p521/src/tests.c` L291, L311, L313 and L379, and `p521/src/tests_exhaustive_order_impl.h` L86 and L102. Every checked value equals canonical 1, so d[1..8] are zero in all six cases. Changing the loop condition at `scalar_impl.h` L501 from `i < 9` to `i < 2` (checking only d[1]) passes every shipped test; a scalar such as `1 + 2^128` with d[2] = 1 would then be reported as one.

### Why it matters

Informational only: the helper is correctly implemented and has no library caller, so there is no runtime consequence. It is a concrete test-coverage defect of the same kind accepted as informational for sibling scalar helpers (see Details).
