# Reproduction — Harden ecmult window macros and wNAF digit types for 16-bit int targets

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_impl.h`
- `p521/src/precomputed_ecmult.h`

## Cited source locations

- `p521/src/ecmult_impl.h:30` (`ecmult_impl.h`) — FND-136878
- `p521/src/precomputed_ecmult.h:20` (`precomputed_ecmult.h`) — FND-136878
- `src/util.h:168-172` (`util.h`) — FND-136878
- `p521/src/ecmult_impl.h:109-119` (`p521_ecmult_table_get_ge_storage`) — FND-119923
- `p521/src/ecmult_impl.h:121-174` (`P521_DEFINE_ECMULT_WNAF`) — FND-119923
- `p521/src/ecmult_impl.h:216-256` (`p521_ecmult`) — FND-119923
- `p521/src/precomputed_ecmult.h:17-24` (`ECMULT_TABLE_SIZE`) — FND-119923
- `src/assumptions.h:23-27` (`UINT_MAX <= UINT32_MAX`) — FND-119923
- `p521/src/p521_impl.h:684-706` (`secp521r1_ec_pubkey_tweak_add`) — FND-119923
- `p521/src/eckey_impl.h:111-122` (`p521_eckey_pubkey_tweak_add`) — FND-119923
- `p521/src/ecmult_impl.h:109-129` (`p521_ecmult_table_get_ge_storage, p521_wnaf_g_t`) — FND-154726
- `p521/src/ecmult_impl.h:235-256` (`p521_ecmult`) — FND-154726
- `p521/src/ecmult_impl.h:468-489` (`p521_ecmult_verify_antipa`) — FND-154726
- `src/assumptions.h:25-28` (`UINT_MAX <= UINT32_MAX`) — FND-154726

## Suggested fix for FND-136878

Wrap the macro parameter in parentheses inside both the preprocessor guard and the static assertion, and apply the same defensive parenthesization to the precomputed table window macro.

## Suggested fix for FND-119923

Compute `carry`, `word`, and the left shift in `P521_DEFINE_ECMULT_WNAF` using 32-bit fixed-width types (`int32_t` and `(uint32_t)carry << w`), and use `int32_t` with `(int32_t)1 << (w - 1)` in `p521_ecmult_table_get_ge_storage`.

## Suggested fix for FND-154726

Change the digit variable in both multiplication loops and the index parameter of the precomputed-table lookup helper to the widened thirty-two-bit signed integer type, and use thirty-two-bit arithmetic in the lookup bounds check and index calculation.
