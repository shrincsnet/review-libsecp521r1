# Reproduction — Stop compilers lowering scalar subtract-with-borrow and conditional-move masks into secret branches

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:58-81` (`p521_u64_subb / p521_sc_gte_n`) — FND-158609
- `p521/src/scalar_impl.h:176-332` (`p521_scalar_set_b66_wide / p521_scalar_set_b66 / p521_scalar_add / p521_scalar_mul`) — FND-158609
- `p521/src/scalar_impl.h:510-521` (`p521_scalar_is_high`) — FND-158609
- `p521/src/modules/schnorrsig/main_impl.h:29-96` (`secp521r1_schnorrsig_sign`) — FND-158609
- `p521/src/modules/schnorrsig/main_impl.h:127-338` (`secp521r1_adaptor_presign / secp521r1_adaptor_adapt / secp521r1_adaptor_extract`) — FND-158609
- `p521/src/modules/hd/main_impl.h:139-209` (`secp521r1_hd_derive_priv`) — FND-158609
- `p521/src/ecmult_gen_impl.h:116-173` (`p521_ecmult_gen_blind`) — FND-158609
- `p521/src/scalar_impl.h:555-566` (`p521_scalar_cmov`) — FND-276962
- `p521/src/modules/schnorrsig/main_impl.h:276-338` (`secp521r1_adaptor_extract`) — FND-276962
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`secp521r1_adaptor_adapt`) — FND-276962
- `p521/src/field_impl.h:25-34` (`p521_fe_equal`) — FND-276962

## Suggested fix for FND-158609

Replace lines 61–63 with a `volatile uint64_t` borrow barrier and two unsigned comparisons (`d0 = a - b; d1 = d0 - bv; *bout = (uint64_t)(a < b) | (uint64_t)(d0 < bv)`), emitting zero `p521_u64_subb` branches across `-O1`..`-Oz`.

## Suggested fix for FND-276962

Build the masks from the sign bit in 16-bit halves (for example broadcast a 32-bit `0 - vflag` into both halves) instead of a 64-bit subtraction, and add a 16-bit disassembly check.
