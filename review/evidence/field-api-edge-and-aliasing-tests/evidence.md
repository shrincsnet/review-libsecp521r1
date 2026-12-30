# Recorded evidence — Add field API edge tests: set_int/add_int range, negate at magnitude 31, normalize_weak, aliasing

Question: Should the field tests exercise the documented API limits (set_int up to 0x7FFF, add_int at high magnitude, negate at m=31, normalize_weak at magnitude 32) and aliased arguments?

## FND-262474 — No p521 test exercises p521_fe_set_int above 127 or p521_fe_add_int with a != 1 or magnitude 6..31

- Severity: **informational** · Reviews: 3
- Full record: [FND-262474](https://shrincs.review/findings/FND-262474/)

p521_fe_set_int and p521_fe_add_int assert 0 <= a <= 0x7FFF under VERIFY, and add_int permits magnitude 31 -> 32. Yet tests pass only 0, 1, or 127 to set_int and only a = 1 to add_int (peaking at magnitude 1 directly, 5 via ellsq), leaving 0x7FFF and magnitudes 6..31 untested.

### What is happening

This report is about the external library `libsecp521r1`, not SHRINCS itself. Across all test and fuzz files, `p521_fe_set_int` is called only with `0`, `1`, or `127`, and `p521_fe_add_int` is called only with `a = 1` (at magnitude `1` directly in `tests.c` line 111, peaking at magnitude `5` indirectly through `ellsq`). No test exercises values above `127` up to `0x7FFF`, `a = 0` or `a > 1` in `add_int`, or input magnitudes `6` through `31`.

### Why it matters

Hardcoding `r->n[0] += 1` in `p521_fe_impl_add_int`, or truncating `a` to 7 bits in `p521_fe_impl_set_int`, passes every test and fuzzer. Current callers remain unaffected because all 23 `set_int` sites pass `0`, `1`, or `127` and all 4 `add_int` sites pass `1`.

## FND-191583 — No p521 test calls p521_fe_negate at the documented maximum magnitude 31

- Severity: **informational** · Reviews: 3
- Full record: [FND-191583](https://shrincs.review/findings/FND-191583/)

tests.c calls p521_fe_negate only with m = 1 (L128, L208). The checked wrapper allows m <= 31 (field_impl.h L199); the 9x58 bias is (2^58 - 1) * 2 * (m + 1), which is 2^64 - 64 at m = 31 and wraps at 32. No pinned test uses m = 31, so an off-by-one in the factor would pass every check.

### What is happening

This is about the P-521 test code, not SHRINCS itself. No pinned test calls the negate helper at m = 31, the documented maximum and the only magnitude where the 9x58 bias constant sits within 64 of exhausting a 64-bit limb. Every test call uses m = 1, so a change to the factor 2*(m+1) or to P521_FE_M that overflows only near 31 would pass all pinned checks.

### Why it matters

m = 31 is the edge of the documented range and the value a future caller at maximum magnitude relies on, so the boundary is unverified. Current results are unaffected: library callers use m from 1 to 6 and the two tests use m = 1.

## FND-249803 — No p521 test calls p521_fe_normalize_weak directly or at maximum magnitude 32

- Severity: **informational** · Reviews: 3
- Full record: [FND-249803](https://shrincs.review/findings/FND-249803/)

run_field_tests (p521/src/tests.c L154-162) tests magnitude-32 b32 on normalize, normalize_var, and normalizes_to_zero(_var), omitting p521_fe_normalize_weak. No pinned test or fuzz harness calls it directly, and indirect callers peak at magnitude 10 (6 in tests.c).

### What is happening

This is a test-coverage gap in the P-521 library, not a runtime bug in current arithmetic or SHRINCS. No test or fuzz file in the P-521 subtree calls `p521_fe_normalize_weak` directly. Indirect callers peak at magnitude 10 (and magnitude 6 inside `tests.c`), so magnitudes 11 through 32 — including the zero-headroom `2^64 - 1` nine-limb carry ceiling at magnitude 32 — are untested.

### Why it matters

Current callers are unaffected: the carry pass preserves value modulo `2^521 - 1` and the magnitude-1 output bound up to magnitude 32 (nine-limb) and 64 (twenty-one-limb), and Co-Z doubling callers supply magnitude at most 2. Still, magnitude 32 is the declared tight boundary, so regressions there would pass all tests.

## FND-124286 — Field tests never check pointer aliasing for add, sub, sub2, or inv

- Severity: **informational** · Reviews: 2
- Full record: [FND-124286](https://shrincs.review/findings/FND-124286/)

In p521/src/tests.c:51-99, run_field_tests iterates p521_fe_vecs[16] with distinct stack buffers and never tests pointer aliasing for p521_fe_add (r==a), p521_fe_sub/sub2 (out==a, out==b, out==a==b), or p521_fe_inv/inv_var (r==x); no test file in p521/ covers these cases.

### What is happening

This finding is about `libsecp521r1` test coverage, not SHRINCS itself. Across `p521/src/tests.c` and all other test files (`test_verify.c`, `tests_exhaustive.c`, `ctime_tests.c`, `fuzz_p521.c`), no test passes aliased pointers to field addition (`r == a`), field subtraction (`out == a`, `out == b`, or `out == a == b`), or field inversion (`r == x`), even though all those aliasing patterns are permitted by the interface.

### Why it matters

All permitted aliasing paths in both limb backends currently read inputs before overwriting outputs or use stack temporaries, so no runtime corruption exists today. However, leaving every permitted in-place pattern for addition, subtraction, and inversion untested means a future change could silently break caller code that updates a field element in place.
