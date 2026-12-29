# Reproduction — Fix aliasing in p521_ge_from_bytes and cover off-curve decoder inputs

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/group.h`
- `p521/src/group_impl.h`
- `p521/src/modules/silentpayments/main_impl.h`

## Cited source locations

- `p521/src/group.h:13-17` (`p521_ge struct layout (p521_fe x, p521_fe y, int infinity)`) — FND-163226
- `p521/src/group.h:74-77` (`declarations of p521_ge_to_bytes, p521_ge_from_bytes, p521_ge_to_bytes_ext, p521_ge_from_bytes_ext (`) — FND-163226
- `p521/src/group_impl.h:865-912` (`p521_ge_to_bytes (L865-873), p521_ge_from_bytes (L879-889), p521_ge_to_bytes_ext (L895-903), p521_ge`) — FND-163226
- `p521/src/field_9x58.h:16-19` (`p521_fe struct (9 x uint64_t = 72 bytes release, 80 bytes VERIFY)`) — FND-163226
- `p521/src/field_21x25.h:16-19` (`p521_fe struct (21 x uint32_t = 84 bytes release, 92 bytes VERIFY)`) — FND-163226
- `p521/src/field_9x58_impl.h:262-272` (`p521_fe_impl_set_bytes_limit (reads 66B into w[9], writes 72B to r->n[0..8])`) — FND-163226
- `p521/src/field_21x25_impl.h:166-198` (`p521_fe32_unpack_bytes (L166-183) and p521_fe_impl_set_bytes_limit (L191-198, writes 84B to r->n[0..`) — FND-163226
- `p521/src/group_impl.h:875-912` (`p521_ge_from_bytes and p521_ge_from_bytes_ext`) — FND-180292
- `p521/src/group_impl.h:343-353` (`p521_ge_is_valid_var curve-equation check`) — FND-180292
- `p521/src/tests.c:506-520` (`direct ext helper tests: P0, infinity, noncanonical x=p`) — FND-180292

## Suggested fix for FND-163226

Parse both 66-byte halves into temporary `p521_fe x, y` locals before writing `*r`, matching `p521_ge_to_bytes` (`L865-873`) (and apply the same pattern in `p521_sp_ge_from_bytes_checked`).

## Suggested fix for FND-180292

Repeat the untrusted-caller requirement on p521_ge_from_bytes_ext, or make it check the curve equation, and add a test with a canonical-range off-curve 132-byte pair confirming callers reject it with p521_ge_is_valid_var; cover non-sentinel first-byte variants.
