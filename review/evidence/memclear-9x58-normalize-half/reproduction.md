# Reproduction — Clear secret limb temporaries in the 9x58 normalize and half routines

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_9x58_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:43-157` (`p521_fe_impl_normalize, p521_fe_impl_normalize_weak, p521_fe_impl_normalize_var, p521_fe_impl_normal`) — FND-323503
- `p521/src/field_9x58_impl.h:443-461` (`p521_fe_impl_half`) — FND-323503
- `p521/src/field_21x25_impl.h:41-130` (`p521_fe_impl_normalize, p521_fe_impl_normalize_weak, p521_fe_impl_normalize_var, p521_fe_impl_normal`) — FND-323503
- `p521/src/field_21x25_impl.h:406-419` (`p521_fe_impl_half`) — FND-323503
- `p521/src/group_impl.h:754-810` (`p521_gej_impl_add_ge`) — FND-323503
- `p521/src/ecmult_gen_impl.h:47-112` (`p521_ecmult_gen`) — FND-323503
- `p521/README.md:74-75` (`Explicit stack scrubbing`) — FND-323503

## Suggested fix for FND-323503

Store the nine limbs in a local array and call secp256k1_memclear_explicit in all five 9x58 helpers, or scrub the stack frame in an assembly wrapper on register-constrained targets.
