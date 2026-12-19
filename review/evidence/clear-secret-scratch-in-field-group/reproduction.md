# Reproduction — Clear secret-dependent scratch variables in field and group helpers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/curves/secp521r1_field_mul.h`
- `p521/src/modinv32_impl.h`
- `p521/tools/gen_curve.py`

## Cited source locations

- `p521/README.md:1-50` (`README.md`) — FND-115480
- `p521/src/modinv32_impl.h:117-169` (`modinv32_impl.h`) — FND-115480
- `p521/src/scalar_impl.h:466-474` (`scalar_impl.h`) — FND-115480
- `p521/src/field_21x25_impl.h:369-378` (`field_21x25_impl.h`) — FND-115480
- `p521/src/curves/secp521r1_field_mul.h:5-83` (`p521_fe_mul_inner, p521_fe_sqr_inner (SECP256K1_WIDEMUL_INT64 branch)`) — FND-108872
- `p521/src/field_21x25_impl.h:41-130` (`p521_fe_impl_normalize, _normalize_weak, _normalize_var, _normalizes_to_zero (clears at L67, L81, L1`) — FND-108872
- `p521/README.md:74-75` (`Security Highlights: Explicit stack scrubbing`) — FND-108872
- `p521/src/ecmult_gen_impl.h:116-173` (`p521_ecmult_gen_blind (ge_offset set at L161, gb cleared at L168)`) — FND-108872
- `p521/tools/gen_curve.py:351-434` (`emit_mul32`) — FND-108872
- `p521/src/group_impl.h:113-124` (`p521_ge_impl_set_gej`) — FND-108872
- `p521/src/curves/secp521r1_field_mul.h:85-155` (`9x58 native p521_fe_mul_inner and p521_fe_sqr_inner with t0..t8 declarations at L98, L132 and copy a`) — FND-117120
- `p521/src/curves/secp521r1_field_mul.h:156-337` (`9x58 int128_struct p521_fe_mul_inner and p521_fe_sqr_inner with t0..t8 declarations at L166, L274 an`) — FND-117120
- `p521/src/field_9x58_impl.h:331-337` (`p521_fe_impl_mul and p521_fe_impl_sqr forward to the inner functions`) — FND-117120
- `p521/README.md:74-75` (`Security Highlights: explicit stack scrubbing`) — FND-117120
- `p521/tools/gen_curve.py:215-348` (`emit_mul64 emits both 9x58 inner function pairs without a memclear`) — FND-117120
- `p521/src/field.h:28-34` (`SECP256K1_WIDEMUL_INT128 selects the 9x58 field`) — FND-117120
- `p521/src/group_impl.h:152-173` (`p521_ge_impl_set_all_gej`) — FND-116110
- `p521/src/group_impl.h:190-227` (`p521_ge_impl_set_all_gej_var`) — FND-116110
- `p521/src/group_impl.h:600-645` (`p521_gej_impl_add_ge_var`) — FND-116110
- `p521/src/modules/silentpayments/main_impl.h:460-510` (`p521_sp_check_label_batch`) — FND-116110
- `p521/src/modules/silentpayments/main_impl.h:620-675` (`secp521r1_silentpayments_recipient_scan_outputs`) — FND-116110
- `p521/src/ecmult_gen_impl.h:99` (`ecmult_gen_impl.h`) — FND-115127
- `p521/include/secp521r1_hd.h:22-23` (`secp521r1_hd.h`) — FND-115127
- `p521/src/eckey_impl.h:23-38` (`eckey_impl.h`) — FND-115127
- `p521/src/group_impl.h:755-756` (`group_impl.h`) — FND-115127

## Suggested fix for FND-115480

Add an explicit memory-clearing call for the tracking variable alongside the other cleared temporaries at the end of the modular inversion function.

## Suggested fix for FND-108872

Clear the array with `secp256k1_memclear_explicit(t, sizeof(t))` after the final copy loop in both functions. The header is generated, so the change belongs in `emit_mul32` in `p521/tools/gen_curve.py`.

## Suggested fix for FND-117120

Clear `t0..t8` with `secp256k1_memclear_explicit` after the final `r` copy in both 9x58 inner functions, and add the same clears in `emit_mul64` in `p521/tools/gen_curve.py` so regeneration keeps them.

## Suggested fix for FND-116110

Call `p521_fe_clear(&u)` before returning from `p521_ge_impl_set_all_gej_var` (`group_impl.h`, line 227), or switch `p521_sp_check_label_batch` (line 475) to constant-time `p521_ge_set_all_gej`.

## Suggested fix for FND-115127

Explicitly zero all address-taken field-element local variables before returning from the elliptic curve addition, doubling, and rescaling helper functions, or clear the stack scratch region after scalar multiplication completes.
