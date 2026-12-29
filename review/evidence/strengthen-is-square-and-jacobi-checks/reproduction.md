# Reproduction — Restore the sqrt cross-check in is_square_var and bound limbs in jacobi32

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_impl.h`
- `p521/src/modinv32.h`
- `p521/src/modinv32_impl.h`
- `p521/src/tests.c`

## Cited source locations

- `p521/src/field_impl.h:327-334` (`p521_fe_is_square_var`) — FND-288664
- `p521/src/field_9x58_impl.h:426-441` (`p521_fe_impl_is_square_var (9x58)`) — FND-288664
- `p521/src/field_21x25_impl.h:389-404` (`p521_fe_impl_is_square_var (21x25)`) — FND-288664
- `p521/src/group_impl.h:262-341` (`p521_ge_table_set_globalz, p521_ge_set_xo_var, p521_ge_x_on_curve_var, p521_ge_x_frac_on_curve_var`) — FND-288664
- `p521/src/tests.c:201-210` (`run_field_tests p521_fe_is_square_var cross-check`) — FND-288664
- `p521/src/tests.c:499-504` (`run_group_tests p521_ge_x_on_curve_var caller`) — FND-288664
- `p521/UPSTREAM.md:42-53` (`Upstream secp256k1 mapping for field_impl.h and group_impl.h`) — FND-288664
- `p521/src/modinv32_impl.h:506-567` (`p521_jacobi32_maybe_var`) — FND-158502
- `p521/src/modinv32.h:40-43` (`p521_jacobi32_maybe_var`) — FND-158502
- `p521/src/field_21x25_impl.h:325-343` (`p521_fe_to_signed30`) — FND-158502
- `p521/src/field_21x25_impl.h:389-404` (`p521_fe_impl_is_square_var`) — FND-158502
- `p521/src/modinv64_impl.h:622-685` (`p521_jacobi64_maybe_var`) — FND-158502

## Suggested fix for FND-288664

Mirror src/field_impl.h lines 422-427 in the wrapper: copy the input, weakly normalize the copy, and assert agreement with p521_fe_sqrt.

## Suggested fix for FND-158502

Document that every input limb lies in 0 to 2^30 - 1, and assert that upper bound in p521_jacobi32_maybe_var.
