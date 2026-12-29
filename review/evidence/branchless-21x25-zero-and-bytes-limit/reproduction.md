# Reproduction — Make 21x25 is_zero and set_bytes_limit comparisons branchless

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ctime_tests.c`
- `p521/src/field_21x25_impl.h`

## Cited source locations

- `p521/src/field_21x25_impl.h:191-198` (`p521_fe_impl_set_bytes_limit`) — FND-293379
- `p521/src/field_21x25_impl.h:166-183` (`p521_fe32_unpack_bytes`) — FND-293379
- `p521/src/field.h:49-62` (`release aliases, p521_fe_set_bytes_limit at L60`) — FND-293379
- `p521/src/ctime_tests.c:73-90` (`constant-time field parsing, buf/over_buf tainted, ok declassified`) — FND-293379
- `src/util.h:341-344` (`SECP256K1_WIDEMUL_INT64 fallback`) — FND-293379
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-293379
- `p521/src/field_21x25_impl.h:146-151` (`p521_fe_impl_is_zero`) — FND-294986
- `p521/src/field.h:49-56` (`p521_fe_is_zero alias at L56`) — FND-294986
- `p521/src/field_impl.h:144-149` (`p521_fe_is_zero wrapper`) — FND-294986
- `src/util.h:323-344` (`SECP256K1_WIDEMUL_INT64 fallback`) — FND-294986
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-294986
- `p521/src/p521_impl.h:262-267` (`secp521r1_pubkey_load p521_fe_is_zero call at L266`) — FND-294986
- `p521/src/field_21x25_impl.h:389-396` (`p521_fe_impl_is_square_var p521_fe_is_zero call at L394`) — FND-294986
- `p521/src/field_21x25_impl.h:146-151` (`p521_fe_impl_is_zero`) — FND-295354
- `p521/src/field.h:49-56` (`p521_fe_is_zero alias at L56`) — FND-295354
- `p521/src/field_impl.h:144-149` (`p521_fe_is_zero wrapper`) — FND-295354
- `src/util.h:323-344` (`SECP256K1_WIDEMUL_INT64 fallback`) — FND-295354
- `p521/src/p521_impl.h:262-267` (`secp521r1_pubkey_load p521_fe_is_zero call at L266`) — FND-295354
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-295354
- `p521/src/field_21x25_impl.h:389-396` (`p521_fe_impl_is_square_var p521_fe_is_zero call at L394`) — FND-295354

## Suggested fix for FND-293379

Build this path with -mcmov, or replace the three equality terms with a branchless mask/compare sequence.

## Suggested fix for FND-294986

Build with -mcmov, or compute the zero test as a mask instead of a compare the compiler turns into a branch (as msp430 and sh-elf do).

## Suggested fix for FND-295354

Compute the zero test as a mask without a compare-branch (as msp430 RPT/RRUX and sh-elf movt do), or route secret tests through a branchless select.
