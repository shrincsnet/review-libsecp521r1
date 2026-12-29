# Reproduction — Clear secret-derived field locals and masks on stack before returning

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_impl.h`
- `p521/src/group_impl.h`
- `p521/src/modinv32_impl.h`

## Cited source locations

- `p521/src/field_impl.h:21-35` (`p521_fe_clear and p521_fe_equal`) — FND-172515
- `p521/src/field_21x25_impl.h:111-130` (`p521_fe_impl_normalizes_to_zero (21x25)`) — FND-172515
- `p521/src/field_9x58_impl.h:139-157` (`p521_fe_impl_normalizes_to_zero (9x58)`) — FND-172515
- `p521/src/modules/schnorrsig/main_impl.h:276-338` (`secp521r1_adaptor_extract`) — FND-172515
- `p521/src/ctime_tests.c:252-269` (`secp521r1_adaptor_extract constant-time test`) — FND-172515
- `p521/README.md:74-75` (`Explicit stack scrubbing guarantee`) — FND-172515
- `p521/src/field_21x25_impl.h:369-387` (`p521_fe_impl_inv and p521_fe_impl_inv_var (21x25)`) — FND-172515
- `p521/src/group_impl.h:586-688` (`p521_gej_impl_add_ge_var (L586-683, madd-2007-bl L600-646) and p521_gej_add_ge_var (L684-688)`) — FND-125790
- `p521/src/modules/silentpayments/main_impl.h:620-675` (`secp521r1_silentpayments_recipient_scan_outputs (L662-664 call to p521_gej_add_ge_var)`) — FND-125790
- `p521/src/modules/silentpayments/main_impl.h:460-510` (`p521_sp_check_label_batch and p521_sp_scan_iter_clear`) — FND-125790
- `p521/src/group_impl.h:390-400` (`p521_gej_impl_set_ge and p521_gej_set_ge (sets z = 1)`) — FND-125790
- `p521/doc/silentpayments.md:17-35` (`P-521 Security Notes (explicit scrubbing of scanning intermediates)`) — FND-125790
- `p521/README.md:74-75` (`Security Highlights: Explicit stack scrubbing`) — FND-125790
- `p521/src/group_impl.h:152-241` (`p521_ge_impl_set_all_gej and p521_ge_impl_set_all_gej_var (TASK-089138 caller sweep)`) — FND-125790
- `p521/src/group_impl.h:116` (`group_impl.h`) — FND-131216
- `p521/src/field_21x25_impl.h:369-378` (`field_21x25_impl.h`) — FND-131216
- `p521/src/modinv32_impl.h:397-437` (`modinv32_impl.h`) — FND-131216
- `p521/src/modules/schnorrsig/main_impl.h:61-63` (`main_impl.h`) — FND-131216

## Suggested fix for FND-172515

Save the zero-normalization boolean locally, explicitly wipe the local difference structure, and then return the saved boolean.

## Suggested fix for FND-125790

Clear the eleven field locals in `p521_gej_impl_add_ge_var` via `p521_fe_clear` before returning, or call a scrubbing Jacobian-plus-affine addition helper from Silent Payments scanning.

## Suggested fix for FND-131216

Explicitly zero both volatile sign mask variables before returning from the normalization helper, matching the existing cleanup of the temporary vector.
