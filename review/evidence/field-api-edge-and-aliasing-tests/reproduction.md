# Reproduction — Add field API edge tests: set_int/add_int range, negate at magnitude 31, normalize_weak, aliasing

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`

## Cited source locations

- `p521/src/tests.c:105-163` (`run_field_tests (only add_int call at L111 passes 1 at mag 1; set_int calls at L117/123/127 pass 127`) — FND-262474
- `p521/src/field_impl.h:124-142` (`p521_fe_set_int_unchecked and p521_fe_add_int VERIFY wrappers (shared 0 <= a && a <= 0x7FFF check; a`) — FND-262474
- `p521/src/field.h:55-124` (`Release-mode aliases (L55, L76), p521_fe_set_int macro with ASSERT_INT_CONST_AND_DO (L86), and p521_`) — FND-262474
- `src/util.h:70-97` (`STATIC_ASSERT (L70-83) and ASSERT_INT_CONST_AND_DO (L85-97, constancy check only, no range bound)`) — FND-262474
- `p521/src/field_9x58_impl.h:192-200` (`9x58 p521_fe_impl_set_int and p521_fe_impl_add_int (unchecked limb-0 (uint64_t)a write/add)`) — FND-262474
- `p521/src/field_21x25_impl.h:136-144` (`21x25 p521_fe_impl_set_int and p521_fe_impl_add_int (unchecked limb-0 (uint32_t)a write/add)`) — FND-262474
- `p521/src/ecmult_impl.h:265-275` (`Only in-scope library call site of p521_fe_add_int (L272: literal 1 on magnitude-1 t2)`) — FND-262474
- `p521/src/tests.c:126-130` (`p521_fe_negate with m = 1 in the non-square test`) — FND-191583
- `p521/src/tests.c:206-210` (`p521_fe_negate with m = 1 in the sqrt consistency check`) — FND-191583
- `src/secp521r1/p521/src/field_impl.h:196-205` (`checked wrapper: VERIFY_CHECK(m >= 0 && m <= 31)`) — FND-191583
- `src/secp521r1/p521/src/field.h:98-99` (`p521_fe_negate macro via ASSERT_INT_CONST_AND_DO`) — FND-191583
- `src/secp521r1/p521/src/field_9x58_impl.h:304-312` (`p521_fe_impl_negate_unchecked: k = 2*(m+1), c = P521_FE_M * k`) — FND-191583
- `src/secp521r1/p521/src/field_9x58.h:13-14` (`P521_FE_M and P521_FE_TOPM`) — FND-191583
- `src/secp521r1/src/util.h:89-97` (`ASSERT_INT_CONST_AND_DO forces an integer constant expression`) — FND-191583
- `p521/src/tests.c:135-163` (`run_field_tests worst-case magnitude stress block (tests b32 on normalize/normalize_var/normalizes_t`) — FND-249803
- `p521/src/field_impl.h:72-101` (`p521_fe_verify (magnitude <= 32) and p521_fe_normalize_weak wrapper (sets magnitude = 1)`) — FND-249803
- `p521/src/field_9x58_impl.h:84-101` (`p521_fe_impl_normalize_weak (9x58 carry pass reaching UINT64_MAX at magnitude 32)`) — FND-249803
- `p521/src/field_21x25_impl.h:70-82` (`p521_fe_impl_normalize_weak (21x25 carry pass fitting uint32_t up to magnitude 64)`) — FND-249803
- `p521/src/ecmult_impl.h:262-296` (`p521_coz_dblu_ge (base-point normalize_weak at L266-267; library-wide peak indirect magnitude 10 at `) — FND-249803
- `p521/src/group_impl.h:600-646` (`p521_gej_impl_add_ge_var madd-2007-bl (peak indirect normalize_weak magnitude 6 in tests.c at L619-6`) — FND-249803
- `p521/src/group.h:32-33` (`P521_GE_X_MAGNITUDE_MAX = 4 and P521_GE_Y_MAGNITUDE_MAX = 3`) — FND-249803
- `p521/src/tests.c:51-99` (`run_field_tests vector loop`) — FND-124286
- `p521/src/field_impl.h:245-326` (`p521_fe_add, mul, sqr, inv, inv_var contracts`) — FND-124286
- `p521/src/field.h:110-115` (`SECP256K1_RESTRICT b on p521_fe_mul`) — FND-124286
- `p521/src/testdata/secp521r1.h:12` (`p521_fe_vecs[2]`) — FND-124286

## Suggested fix for FND-262474

Add `run_field_tests` cases testing `p521_fe_set_int` at `0x7FFF` and `p521_fe_add_int` at `a = 0`, `a = 0x7FFF`, and `p521_fe_get_bounds(&b31, 31)`, optionally adding `STATIC_ASSERT(0 <= (a) && (a) <= 0x7FFF)` to `p521_fe_set_int`.

## Suggested fix for FND-191583

Add a test that calls `p521_fe_negate` with m = 31 on a magnitude-1 element, normalises the result, and checks it equals the negation modulo p in both the 9x58 and 21x25 builds. The existing tests at lines 127–130 and 206–209 show the form.

## Suggested fix for FND-249803

In `p521/src/tests.c` (lines 154 to 162), call `p521_fe_normalize_weak` on copies of `b32`, `b32` with limb 0 decremented by 1 (`64*p - 1`), and a magnitude-32 input whose top-limb low bits are all ones (producing `TOPM + 63`), verifying output residue and magnitude-1 invariants under both backends.

## Suggested fix for FND-124286

Add deterministic aliasing checks inside `run_field_tests` (`p521/src/tests.c`) covering `p521_fe_add(&c, &c)`, `p521_fe_sub` and `p521_fe_sub2` for `out == a`, `out == b`, and `out == a == b`, `p521_fe_mul(&c, &c, &b)`, and `p521_fe_inv(&c, &c)` / `p521_fe_inv_var(&c, &c)`.
