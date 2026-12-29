# Reproduction — Reject nonzero limbs on magnitude-0 elements in the field verifier

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_21x25_impl.h`
- `p521/src/field_9x58_impl.h`
- `p521/src/tests.c`

## Cited source locations

- `p521/src/field_9x58_impl.h:296-304` (`p521_fe_impl_sub_unchecked`) — FND-121131
- `p521/src/field_9x58_impl.h:19-32` (`p521_fe_impl_verify`) — FND-121131
- `p521/src/field_impl.h:72-84` (`p521_fe_verify`) — FND-121131
- `p521/src/field_impl.h:207-218` (`p521_fe_sub_unchecked`) — FND-121131
- `p521/src/field_21x25_impl.h:227-233` (`p521_fe_impl_sub_unchecked (21x25)`) — FND-121131
- `p521/src/field_impl.h:72-75` (`field_impl.h`) — FND-122443
- `p521/src/field_9x58_impl.h:19-26` (`field_9x58_impl.h`) — FND-122443
- `p521/src/field_9x58.h:12-14` (`field_9x58.h`) — FND-122443
- `p521/src/field_impl.h:72-84` (`field_impl.h`) — FND-122847
- `p521/src/field_9x58_impl.h:21` (`field_9x58_impl.h`) — FND-122847
- `p521/src/field_21x25_impl.h:19` (`field_21x25_impl.h`) — FND-122847
- `p521/src/tests.c:65` (`tests.c`) — FND-122847
- `p521/src/field_impl.h:72-84` (`p521_fe_verify and p521_fe_verify_magnitude`) — FND-144760
- `p521/src/field_impl.h:196-253` (`p521_fe_negate_unchecked and p521_fe_add`) — FND-144760
- `p521/src/field_9x58.h:12-19` (`P521_FE_M and P521_FE_TOPM (9x58)`) — FND-144760
- `p521/src/field_9x58_impl.h:18-41` (`p521_fe_impl_verify and p521_fe_impl_get_bounds (9x58)`) — FND-144760
- `p521/src/field_9x58_impl.h:286-329` (`p521_fe_impl_negate_unchecked and p521_fe_impl_add (9x58)`) — FND-144760
- `p521/src/field_21x25.h:12-19` (`P521_FE_M and P521_FE_TOPM (21x25)`) — FND-144760
- `p521/src/field_21x25_impl.h:16-39` (`p521_fe_impl_verify and p521_fe_impl_get_bounds (21x25)`) — FND-144760
- `p521/src/field_21x25_impl.h:219-252` (`p521_fe_impl_negate_unchecked and p521_fe_impl_add (21x25)`) — FND-144760
- `p521/src/field.h:16-19` (`magnitude and normalized contract`) — FND-117542
- `p521/src/field_impl.h:71-84` (`p521_fe_verify and p521_fe_verify_magnitude`) — FND-117542
- `p521/src/field_9x58_impl.h:18-32` (`p521_fe_impl_verify 9x58: m = normalized ? 1 : 2*magnitude`) — FND-117542
- `p521/src/field_21x25_impl.h:16-30` (`p521_fe_impl_verify 21x25: m = normalized ? 1 : 2*magnitude`) — FND-117542
- `p521/src/field_impl.h:207-231` (`p521_fe_sub_unchecked and p521_fe_sub2_unchecked wrappers`) — FND-117542
- `p521/src/field_9x58_impl.h:296-314` (`p521_fe_impl_sub_unchecked and p521_fe_impl_sub2_unchecked 9x58 loops`) — FND-117542
- `p521/src/field_21x25_impl.h:227-241` (`p521_fe_impl_sub_unchecked and p521_fe_impl_sub2_unchecked 21x25 loops`) — FND-117542
- `p521/src/field_9x58.h:12-14` (`P521_FE_M = 0x03ffffffffffffff and P521_FE_TOPM = 0x01ffffffffffffff`) — FND-117542
- `p521/src/field_21x25.h:12-14` (`P521_FE_M = 0x01ffffff and P521_FE_TOPM = 0x001fffff`) — FND-117542

## Suggested fix for FND-121131

In `p521_fe_impl_verify` (both 9x58 and 21x25), set `m = a->normalized ? a->magnitude : 2 * a->magnitude` so `magnitude == 0` always forces all limbs to zero.

## Suggested fix for FND-122443

Update the field verifier to reject nonzero limbs whenever magnitude is zero, or adjust the normalized limb bound so that magnitude zero strictly enforces zero limbs.

## Suggested fix for FND-122847

Either forbid nonzero limbs when magnitude is zero in the field verifier, or tighten the subtraction magnitude bound to account for normalized magnitude-zero inputs.

## Suggested fix for FND-144760

Qualify the `p521_fe_add` bound to elements whose `magnitude == 0` implies all-zero limbs (not merely `P521_FE_VERIFY`-valid inputs), or tighten `p521_fe_impl_verify` so `magnitude == 0` requires `d[i] == 0` even when `normalized == 1`.

## Suggested fix for FND-117542

Either reject normalized magnitude-0 elements with nonzero limbs in P521_FE_VERIFY, or require magnitude at least 1 for normalized elements, and correct the record's m=0 coincidence and no-defect statements.
