# Recorded evidence — Add boundary and magnitude tests for field operations

Question: Should tests.c cover the field-operation edge cases that currently pass under mutation: squaring a non-canonical zero, sub/sub2 at high magnitude, equal/cmp_var boundaries, STORAGE_CONST packing, and fe_clear?

## FND-121401 — No test verifies p521_fe_sqr_inner on the non-canonical zero a = 2^521 - 1

- Severity: **informational** · Reviews: 3
- Full record: [FND-121401](https://shrincs.review/findings/FND-121401/)

Every test call to p521_fe_sqr in p521/src/tests.c squares either normalized inputs strictly below p (L82, L94, L96, L132, L142, L204) or b8 = 16*p (L145). Although tests.c constructs a = p = 2^521 - 1 at L105 and L111, it never passes a = p to p521_fe_sqr.

### What is happening

This is a test-coverage gap in `libsecp521r1`. No test in the repository ever passes the non-canonical zero `a = p = 2^521 - 1` to `p521_fe_sqr`. Every test call in `p521/src/tests.c` squares either normalized inputs strictly less than `p` (lines 82, 94, 96, 132, 142, and 204) or `b8 = 16 * p` at magnitude 8 (line 145). The `a = p` elements created at lines 105 and 111 are checked only with `p521_fe_normalizes_to_zero`.

### Why it matters

Clean-room tracing of `p521_fe_sqr_inner` on 9x58 confirms `a = p` maps cleanly back to `r = p` (`0 mod p`, `normalized = 0`), so there is no runtime flaw today. However, because `p^2` is a fixed point returning non-canonical `p` rather than all-zero limbs, skipping an explicit `p521_fe_sqr` test on `a = p` leaves that boundary behavior untested.

## FND-121399 — No test invokes P521_FE_STORAGE_CONST on p-1, 2^520, or alternating-bit patterns

- Severity: **informational** · Reviews: 3
- Full record: [FND-121399](https://shrincs.review/findings/FND-121399/)

P521_FE_STORAGE_CONST (field_9x58.h:26, field_21x25.h:26) is never invoked by any unit test; it appears only in precomputed_ecmult*.c tables. Scanning all 8,896 table entries confirms zero match p-1, 2^520, or alternating bits, leaving macro word-packing edge patterns untested.

### What is happening

This is a test-coverage gap in `libsecp521r1`. No test file (`p521/src/tests.c`, `test_verify.c`, `tests_exhaustive.c`, `tests_exhaustive_order_impl.h`, `ctime_tests.c`, or `test_link.c`) ever invokes `P521_FE_STORAGE_CONST`. The macro appears only in the generated precomputed tables (`p521/src/precomputed_ecmult.c` and `precomputed_ecmult_gen.c`), and scanning all 8,896 table invocations confirms none encode `p - 1`, `2^520`, or alternating-bit patterns (`0x55..55` or `0xaa..aa`).

### Why it matters

The macro definitions currently map `w0..w16` properly on both backends, so there is no runtime flaw today. However, because `P521_FE_STORAGE_CONST` is never directly unit-tested on bit-boundary or alternating-bit patterns, a subtle word-order or shift typo affecting `w16` (bit 520) or odd/even word pairing would rely solely on indirect table tests to surface.

## FND-121135 — No test covers p521_fe_cmp_var self-aliasing, equal values, or lower-limb boundaries

- Severity: **informational** · Reviews: 3
- Full record: [FND-121135](https://shrincs.review/findings/FND-121135/)

p521/src/tests.c:216 is the sole test call to p521_fe_cmp_var across the entire repository and only compares two distinct random field elements. Self-aliasing (&a, &a), deterministic equality (return 0), and single-limb differences where upper limbs match are completely untested.

### What is happening

This is a test-coverage gap in `libsecp521r1`. The entire repository has only one test call to `p521_fe_cmp_var` (`p521/src/tests.c`, line 216), inside a randomized loop comparing two distinct variables `&a` and `&b`. No test checks self-aliasing (`&a, &a`), deterministic equality returning `0`, or pairs whose upper limbs match and differ only at lower-limb boundaries (such as `2^58 - 1` vs `2^58`, `2^25 - 1` vs `2^25`, `0` vs `1`, or `p - 2` vs `p - 1`).

### Why it matters

The implementation currently handles all limbs and aliasing properly, so there is no runtime flaw today. However, because independent random 521-bit elements almost always differ in the top limb, the descending loop exits on its first step, so a regression stopping before limb 0 or mishandling equality would pass all tests undetected. (`VERIFY_CHECK` aborts are intentionally not triggered in unit tests.)

## FND-121290 — No test exercises p521_fe_sub at max m = 31 or with zero a against max-magnitude b

- Severity: **informational** · Reviews: 3
- Full record: [FND-121290](https://shrincs.review/findings/FND-121290/)

p521_fe_sub_unchecked (field_impl.h:208-218) allows m up to 31, yet tests.c:65 is the sole test call to p521_fe_sub and uses only m = 1 on normalized vectors. The magnitude stress block (tests.c:135-162) omits p521_fe_sub, leaving m = 31 (c = 64*M) and zero-a margins untested.

### What is happening

This is a test-coverage gap in `libsecp521r1`. Across the entire test suite, `p521/src/tests.c` line 65 (`p521_fe_sub(&c, &a, &b, 1)`) is the sole test call to `p521_fe_sub`, exercising only `m = 1` on normalized vectors. The worst-case magnitude stress block (`p521/src/tests.c`, lines 135-162) omits `p521_fe_sub` completely, so neither max `m = 31` (`k = 64`, `c = 64 * M_i`) nor zero `a` limbs against maximal unnormalized `b` (`2 * m * M_i`) is ever tested.

### Why it matters

Clean-room arithmetic confirms `m = 31` stays within word width (`0xffffffffffffffc0 < 2^64` on 9x58; `0x7fffffc0 < 2^32` on 21x25) and leaves a `2 * M_i` non-underflow margin at `a = 0, b = 62 * M_i`, so there is no runtime flaw today. However, any future change to the bias multiplier `k` or upper magnitude bound would pass every test undetected.

## FND-121652 — Unit tests never exercise p521_fe_equal at boundary magnitudes 0 or 30

- Severity: **informational** · Reviews: 3
- Full record: [FND-121652](https://shrincs.review/findings/FND-121652/)

p521_fe_equal (field_impl.h:25-35) allows a->magnitude in {0, 1} and b->magnitude in [0, 30]. Across all 24 test call sites (tests.c and ctime_tests.c), magnitude 0 is never passed as a or b, and b->magnitude never exceeds 18 (tests.c:152), leaving both 0 and 30 untested.

### What is happening

This is a test-coverage gap in `libsecp521r1`. Across all 24 test calls to `p521_fe_equal` (`p521/src/tests.c` and `p521/src/ctime_tests.c`), magnitude `1` is exercised, but boundary magnitudes `0` and `30` are never tested. No test passes a magnitude-0 operand (from `p521_fe_set_int(0)` or `p521_fe_get_bounds(0)`) as `a` or `b`, and the highest `b->magnitude` reached anywhere is `18` (`p521/src/tests.c`, line 152).

### Why it matters

Static inspection confirms `p521_fe_equal` stays within magnitude `32` (limbs `<= 64 * M_i`) at `b->magnitude == 30`, so there is no runtime flaw today. However, because neither the lower magnitude-0 boundary nor the upper magnitude-30 ceiling is tested, a regression lowering the safe magnitude sum or mishandling magnitude-0 inputs would pass every test undetected.

## FND-263615 — No p521 test exercises p521_fe_sub2 above m=1 or with unnormalized magnitude-m limbs

- Severity: **informational** · Reviews: 3
- Full record: [FND-263615](https://shrincs.review/findings/FND-263615/)

p521/src/tests.c:70 is the sole test call to p521_fe_sub2 and runs only m=1 on normalized inputs (limbs <= M), while tests.c:135-162 omits sub2. Mutating k=2*(2*m+1) to 2*(m+1) or 6*m passes every pinned test in both backends and -DVERIFY despite corrupting m>=2 or m>=11.

### What is happening

This issue is about `rbitcoin-org/libsecp521r1`, not SHRINCS itself. The only test call to `p521_fe_sub2` is at `p521/src/tests.c` line 70, with `m = 1` on normalized inputs (limbs `<= M`, half the magnitude-1 bound `2*M`). The stress block at lines 135-162 omits `p521_fe_sub2`, and the sole production call (`p521/src/group_impl.h:493`) also uses `m = 1` on magnitude-1 inputs. Neither `m = 15` nor unnormalized magnitude-`m` subtrahends are tested.

### Why it matters

No current production output is wrong, since the single production caller uses `m = 1` with magnitude-1 inputs. However, changing `k = 2*(2*m + 1)` to `2*(m + 1)` passes every pinned test on both backends and debug builds while underflowing at `m = 2`. Changing `k` to `6*m` matches at `m = 1` yet wraps 64-bit multiplication on `9x58` for `m >= 11`.

## FND-121648 — No test validates p521_fe_clear or stack scrubbing of secret temporaries

- Severity: **informational** · Reviews: 3
- Full record: [FND-121648](https://shrincs.review/findings/FND-121648/)

Exhaustive search across all pinned test files (tests.c, test_verify.c, ctime_tests.c, tests_exhaustive.c, tests_exhaustive_order_impl.h) finds zero calls to p521_fe_clear or secp256k1_memclear_explicit and zero tests checking stack frames for scrubbed secret temporaries.

### What is happening

This is a test-coverage gap in `libsecp521r1`. Across the entire test suite (`p521/src/tests.c`, `test_verify.c`, `ctime_tests.c`, `tests_exhaustive.c`, `tests_exhaustive_order_impl.h`, and `test_link.c`), zero tests ever invoke `p521_fe_clear` or `secp256k1_memclear_explicit`, and zero tests inspect stack frames after secret-bearing operations to confirm that secret temporaries are scrubbed.

### Why it matters

`p521_fe_clear` itself properly forwards `sizeof(p521_fe)` to `secp256k1_memclear_explicit`, so the helper has no bug today. However, the complete absence of clearing and stack-scrubbing tests allowed real production scrubbing omissions in field and group operations to pass CI undetected, and any future dead-store elimination regression in `p521_fe_clear` would likewise go unnoticed.
