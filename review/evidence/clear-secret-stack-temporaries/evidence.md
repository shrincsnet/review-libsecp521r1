# Recorded evidence — Wipe secret-dependent stack temporaries in group and ecmult code

Question: Should the group and ecmult routines clear their secret-derived stack temporaries (wNAF digits, blind zz, Jacobian intermediates) before returning?

## FND-110796 — p521_ecmult leaves secret tweak wNAF digits on the stack after keypair tweak addition

- Severity: **low** · Reviews: 3
- Full record: [FND-110796](https://shrincs.review/findings/FND-110796/)

p521_ecmult leaves wnaf_ng_buf and the scalar copy s in P521_DEFINE_ECMULT_WNAF uncleared. On the non-built-context keypair_tweak_add path, secp521r1_ec_pubkey_tweak_add_helper passes the secret tweak66 scalar into p521_ecmult as ng, leaving recoverable wNAF digits of the secret tweak on the stack.

### What is happening

This is not about SHRINCS. The wNAF digit array encodes the scalar `ng`: summing each stored digit times its bit weight reproduces the input scalar modulo the curve order. Since `p521_ecmult` never clears `wnaf_ng_buf` or the scalar copy inside the macro, the secret tweak remains in dead stack memory after return. Other secret-handling functions clear their intermediates, so this is an omission.

### Why it matters

Yes, as a defense-in-depth secret-residue defect. A local observer able to read residual stack memory can reconstruct the tweak used by the non-built-context branch, which is taken whenever `ecmult_gen` is not built (for example a static context). The omission does not break signatures normally, but it violates the stack-clearing discipline.

## FND-108164 — p521_gej_impl_rescale returns without clearing squared projective blind zz

- Severity: **low** · Reviews: 2
- Full record: [FND-108164](https://shrincs.review/findings/FND-108164/)

In rbitcoin-org/libsecp521r1, p521_gej_impl_rescale computes local zz = s^2 and returns without calling p521_fe_clear(&zz). On the ecmult_gen path, s is the secret proj_blind, leaving recoverable blinding material on the stack contrary to p521/README.md lines 74-75.

### What is happening

This finding is about rbitcoin-org/libsecp521r1, not SHRINCS itself. In p521/src/group_impl.h lines 812-820, p521_gej_impl_rescale sets local zz to s squared, multiplies r->x and r->y by zz, multiplies r->y and r->z by s, and returns without calling p521_fe_clear on zz. Its wrapper at lines 821-825 adds no clear. The sole non-test caller (p521/src/ecmult_gen_impl.h line 96) passes the secret proj_blind as s.

### Why it matters

Point arithmetic stays correct. However, because the field prime is 2 to the 521 minus 1 (3 mod 4), a square root of zz recovers proj_blind up to sign, and either sign gives the same affine point. Reading dead stack bytes needs a separate memory-read flaw and does not directly reveal signing keys, so this is a low-severity scrubbing gap.

## FND-108185 — p521_gej_impl_add_ge and p521_gej_impl_double leave secret Jacobian intermediates unwiped on stack

- Severity: **low** · Reviews: 2
- Full record: [FND-108185](https://shrincs.review/findings/FND-108185/)

In rbitcoin-org/libsecp521r1, p521_gej_impl_add_ge (14 p521_fe locals + degenerate), p521_gej_impl_double (6 p521_fe locals), and p521_ge_impl_set_gej (2 p521_fe locals) omit secp256k1_memclear_explicit, leaving 1,468+ secret-dependent bytes on stack after ecmult_const/ecmult_gen return.

### What is happening

This is not about SHRINCS. None of those three constant-time group routines clear their stack temporaries before returning: `p521_gej_impl_add_ge` leaves 14 `p521_fe` locals plus `degenerate` unwiped, `p521_gej_impl_double` leaves 6 `p521_fe` locals unwiped, and `p521_ge_impl_set_gej` leaves `z2` and `z3` unwiped.

### Why it matters

Yes, as a low-severity defense-in-depth defect. Because these inline routines hold live Jacobian intermediate coordinates of secret scalar multiplications (including completely unblinded intermediates in `p521_ecmult_const`), over 1.4 KB of secret-dependent field bytes remain in dead stack memory after callers finish their explicit scrubbing.
