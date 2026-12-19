# Reproduction — Wipe secret-dependent stack temporaries in group and ecmult code

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_impl.h`
- `p521/src/group_impl.h`

## Cited source locations

- `p521/src/ecmult_impl.h:134-169` (`P521_DEFINE_ECMULT_WNAF (signed wNAF macro)`) — FND-110796
- `p521/src/ecmult_impl.h:176-257` (`p521_ecmult`) — FND-110796
- `p521/src/eckey_impl.h:111-122` (`p521_eckey_pubkey_tweak_add`) — FND-110796
- `p521/src/p521_impl.h:684-692` (`secp521r1_ec_pubkey_tweak_add_helper`) — FND-110796
- `p521/src/modules/extrakeys/main_impl.h:82-127` (`secp521r1_keypair_tweak_add`) — FND-110796
- `p521/src/group_impl.h:812-825` (`p521_gej_impl_rescale, p521_gej_rescale`) — FND-108164
- `p521/src/ecmult_gen_impl.h:94-98` (`p521_ecmult_gen (sole non-test caller of p521_gej_rescale)`) — FND-108164
- `p521/src/ecmult_gen_impl.h:116-173` (`p521_ecmult_gen_blind`) — FND-108164
- `p521/src/field_impl.h:21-23` (`p521_fe_clear`) — FND-108164
- `p521/src/field_impl.h:37-65` (`p521_fe_sqrt`) — FND-108164
- `p521/README.md:74-75` (`Explicit stack scrubbing guarantee`) — FND-108164
- `src/util.h:270-276` (`secp256k1_memclear_explicit`) — FND-108164
- `p521/src/group_impl.h:754-810` (`p521_gej_impl_add_ge and p521_gej_add_ge`) — FND-108185
- `p521/src/group_impl.h:467-504` (`p521_gej_impl_double and p521_gej_double`) — FND-108185
- `p521/src/group_impl.h:113-129` (`p521_ge_impl_set_gej and p521_ge_set_gej`) — FND-108185
- `p521/src/ecmult_const_impl.h:100-124` (`p521_ecmult_const (calls p521_gej_double and p521_gej_add_ge, scrubs own locals)`) — FND-108185
- `p521/src/ecmult_gen_impl.h:94-112` (`p521_ecmult_gen (calls p521_gej_add_ge and p521_gej_double, scrubs own locals)`) — FND-108185
- `p521/README.md:74-75` (`Explicit stack scrubbing security highlight`) — FND-108185

## Suggested fix for FND-110796

Clear `wnaf_ng_buf` and related wNAF arrays before `p521_ecmult` returns, clear `s` inside `P521_DEFINE_ECMULT_WNAF`, and test the non-built-context `keypair_tweak_add` path for scrubbing.

## Suggested fix for FND-108164

Call p521_fe_clear on zz after line 817 of p521/src/group_impl.h, once zz is no longer read, to wipe it via secp256k1_memclear_explicit.

## Suggested fix for FND-108185

Clear the stack `p521_fe` temporaries and `degenerate` via `p521_fe_clear` / `secp256k1_memclear_explicit` at the end of `p521_gej_impl_add_ge`, `p521_gej_impl_double`, and `p521_ge_impl_set_gej` (or clear a bounded scratch buffer once per `ecmult_gen` / `ecmult_const` call to avoid per-step overhead).
