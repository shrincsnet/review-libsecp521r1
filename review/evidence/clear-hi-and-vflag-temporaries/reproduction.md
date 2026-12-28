# Reproduction — Clear leftover secret temporaries in field set_bytes_mod and conditional-move helpers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/README.md`
- `p521/src/field_21x25_impl.h`
- `p521/src/field_9x58_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:252-260` (`p521_fe_impl_set_bytes_mod: w[9] cleared at L259; hi local at L254-258`) — FND-121381
- `p521/src/field_21x25_impl.h:185-189` (`p521_fe_impl_set_bytes_mod: hi local with no clear`) — FND-121381
- `p521/README.md:74-75` (`Explicit stack scrubbing: secret temporaries wiped via secp256k1_memclear_explicit`) — FND-121381
- `src/util.h:237-276` (`secp256k1_memzero_explicit and secp256k1_memclear_explicit`) — FND-121381
- `p521/src/ecmult_gen_impl.h:139-172` (`p521_ecmult_gen_blind passes secret blind_out to p521_fe_set_bytes_mod and clears blind_out at L172`) — FND-121381
- `p521/src/field_impl.h:167-173` (`p521_fe_set_bytes_mod wrapper sets magnitude and normalized and calls impl`) — FND-121381
- `p521/src/field_9x58_impl.h:339-370` (`p521_fe_impl_cmov (L341) and p521_fe_storage_cmov (L361) declare volatile int vflag without clearing`) — FND-169900
- `p521/src/ecmult_const_impl.h:41-124` (`p521_ecmult_const_table_get (L52-56) and p521_ecmult_const cleanup (L116-123)`) — FND-169900
- `p521/src/eckey_impl.h:126-140` (`p521_eckey_pubkey_tweak_mul calling p521_ecmult_const`) — FND-169900

## Suggested fix for FND-121381

Clear `hi` with `secp256k1_memclear_explicit(&hi, sizeof(hi))` after adding it to `r->n[0]` in both backends, and keep the existing `w` clear. To remove the `w` copies from caller-saved registers, document the register boundary or build with a compiler option that zeroes used caller-saved registers.

## Suggested fix for FND-169900

Add `vflag = 0;` before returning from `p521_fe_impl_cmov` and `p521_fe_storage_cmov` (in both the 9x58 and 21x25 field backends) so the compiler must emit a clearing volatile store for every materialized flag slot.
