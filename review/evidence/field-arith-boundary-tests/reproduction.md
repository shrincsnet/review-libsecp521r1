# Reproduction — Add boundary and magnitude tests for field operations

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`

## Cited source locations

- `p521/src/curves/secp521r1_field_mul.h:123-155` (`p521_fe_sqr_inner (9x58 native uint128)`) — FND-121401
- `p521/src/tests.c:81-147` (`run_field_tests p521_fe_sqr calls and a = p block`) — FND-121401
- `p521/src/field_9x58.h:25-36` (`P521_FE_STORAGE_CONST (9x58)`) — FND-121399
- `p521/src/field_21x25.h:25-33` (`P521_FE_STORAGE_CONST (21x25)`) — FND-121399
- `p521/src/tests.c:165-181` (`run_field_tests storage roundtrip (no P521_FE_STORAGE_CONST)`) — FND-121399
- `p521/src/field_impl.h:158-165` (`p521_fe_cmp_var`) — FND-121135
- `p521/src/field_9x58_impl.h:211-218` (`p521_fe_impl_cmp_var (9x58)`) — FND-121135
- `p521/src/field_21x25_impl.h:157-164` (`p521_fe_impl_cmp_var (21x25)`) — FND-121135
- `p521/src/tests.c:212-222` (`run_field_tests sole p521_fe_cmp_var test`) — FND-121135
- `p521/src/field_impl.h:207-218` (`p521_fe_sub_unchecked`) — FND-121290
- `p521/src/field_9x58_impl.h:296-304` (`p521_fe_impl_sub_unchecked (9x58)`) — FND-121290
- `p521/src/field_21x25_impl.h:227-233` (`p521_fe_impl_sub_unchecked (21x25)`) — FND-121290
- `p521/src/tests.c:64-68` (`run_field_tests sole p521_fe_sub test`) — FND-121290
- `p521/src/tests.c:135-162` (`run_field_tests worst-case magnitude stress block`) — FND-121290
- `p521/src/field_impl.h:25-36` (`p521_fe_equal`) — FND-121652
- `p521/src/field_impl.h:336-355` (`p521_fe_get_bounds and p521_fe_half magnitude updates`) — FND-121652
- `p521/src/tests.c:135-162` (`run_field_tests magnitude stress block (max fe_equal b mag = 18)`) — FND-121652
- `p521/src/field_impl.h:207-231` (`p521_fe_sub_unchecked, p521_fe_sub2_unchecked`) — FND-263615
- `p521/src/field_9x58_impl.h:296-314` (`p521_fe_impl_sub_unchecked, p521_fe_impl_sub2_unchecked`) — FND-263615
- `p521/src/field_21x25_impl.h:227-241` (`p521_fe_impl_sub_unchecked, p521_fe_impl_sub2_unchecked`) — FND-263615
- `p521/src/tests.c:64-75` (`run_field_tests p521_fe_sub and p521_fe_sub2 vector checks`) — FND-263615
- `p521/src/tests.c:135-162` (`run_field_tests worst-case magnitude stress block`) — FND-263615
- `p521/src/group_impl.h:492-496` (`p521_gej_impl_double sole production p521_fe_sub2 call`) — FND-263615
- `p521/src/ecmult_impl.h:276-280` (`p521_coz_dblu_ge highest-magnitude p521_fe_sub call (m=8)`) — FND-263615
- `p521/src/field_impl.h:21-24` (`p521_fe_clear`) — FND-121648
- `p521/src/tests.c:44-99` (`run_field_tests (no p521_fe_clear test)`) — FND-121648
- `p521/src/ctime_tests.c:40-58` (`ctime_tests field inversion (no stack-scrubbing test)`) — FND-121648

## Suggested fix for FND-121401

In `p521/src/tests.c` right after line 107 (where `a = p = 2^521 - 1` is already constructed), call `p521_fe_sqr(&c, &a)`, assert `p521_fe_normalizes_to_zero(&c) == 1`, normalize `c`, and verify `p521_fe_is_zero(&c) == 1`.

## Suggested fix for FND-121399

Add deterministic tests in `p521/src/tests.c` constructing `p521_fe_storage` values via `P521_FE_STORAGE_CONST` for `0`, `1`, `p - 1`, `2^520`, and alternating-bit patterns (`0x55..55`, `0xaa..aa`), unpacking each with `p521_fe_from_storage`, and comparing `p521_fe_get_bytes` against the exact expected 66-byte big-endian encodings.

## Suggested fix for FND-121135

Add deterministic checks in `p521/src/tests.c` calling `p521_fe_cmp_var` on `(&a, &a)` and equal distinct copies (expecting `0`), `0` vs `1`, `p - 2` vs `p - 1`, and pairs matching in all upper limbs and differing by `1` across each 58-bit and 25-bit limb boundary.

## Suggested fix for FND-121290

In the magnitude stress block of `p521/src/tests.c` (lines 135-162), test `p521_fe_sub(&r, &zero, &b31, 31)` with `b31 = p521_fe_get_bounds(31)` (and `m = 30` with `a` of magnitude `1`), checking both exact modular residue after normalization and `VERIFY` bounds.

## Suggested fix for FND-121652

In the magnitude stress block of `p521/src/tests.c` (lines 135-162), construct `z` via `p521_fe_set_int(&z, 0)` (magnitude `0`) and `b30` via `p521_fe_get_bounds(&b30, 30)` (magnitude `30`, congruent to `0 mod p`), and assert `p521_fe_equal(&z, &b30) == 1`, `p521_fe_equal(&z, &z) == 1`, and `p521_fe_equal(&p521_fe_one, &b30) == 0`.

## Suggested fix for FND-263615

Add `p521_fe_sub2` cases to `p521/src/tests.c:135-162`: `m = 15` with `a = p521_fe_get_bounds(1)` and `b = p521_fe_get_bounds(15)`; `m = 15` with `a = 0` and `b = p521_fe_get_bounds(15)`; and `m = 2` with `a = 0` and `b = p521_fe_get_bounds(2)`.

## Suggested fix for FND-121648

Add a unit test in `p521/src/tests.c` populating a `p521_fe` with non-zero bytes, calling `p521_fe_clear`, and verifying via a `volatile unsigned char *` read that all `sizeof(p521_fe)` bytes are zero, plus a stack-watermark scrubbing test after signing and scalar multiplication.
