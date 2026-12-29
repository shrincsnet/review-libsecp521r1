# Reproduction — Add limb-range VERIFY checks to p521_fe_from_signed62 and p521_fe_from_signed30

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_21x25_impl.h`
- `p521/src/field_9x58_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:386-399` (`p521_fe_from_signed62`) — FND-257569
- `p521/src/field_9x58_impl.h:406-424` (`p521_fe_impl_inv, p521_fe_impl_inv_var`) — FND-257569
- `p521/src/field_21x25_impl.h:345-362` (`p521_fe_from_signed30`) — FND-257569
- `p521/src/field_21x25_impl.h:369-387` (`p521_fe_impl_inv, p521_fe_impl_inv_var`) — FND-257569
- `p521/src/field_impl.h:305-325` (`p521_fe_inv, p521_fe_inv_var`) — FND-257569
- `p521/src/modinv64_impl.h:95-134` (`p521_modinv64_normalize_62 entry and exit limb VERIFY_CHECKs`) — FND-257569
- `p521/src/modinv32_impl.h:66-104` (`p521_modinv32_normalize_30 entry and exit limb VERIFY_CHECKs`) — FND-257569
- `p521/src/field_9x58.h:25-36` (`P521_FE_STORAGE_CONST`) — FND-257569

## Suggested fix for FND-257569

Add VERIFY_CHECK assertions at entry to p521_fe_from_signed62 (limbs 0-7 shifted right by 62 equal 0, limb 8 shifted right by 25 equals 0) and p521_fe_from_signed30 (limbs 0-16 shifted right by 30 equal 0, limb 17 shifted right by 11 equals 0).
