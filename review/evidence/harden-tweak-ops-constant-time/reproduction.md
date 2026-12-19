# Reproduction — Make pubkey and keypair tweak operations constant-time with respect to the tweak

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_extrakeys.h`
- `p521/src/ctime_tests.c`
- `p521/src/eckey_impl.h`
- `p521/src/modules/extrakeys/main_impl.h`
- `p521/src/p521_impl.h`

## Cited source locations

- `p521/src/eckey_impl.h:130-139` (`p521_eckey_pubkey_tweak_mul`) — FND-106429
- `p521/src/p521_impl.h:728-749` (`secp521r1_ec_pubkey_tweak_mul`) — FND-106429
- `p521/src/p521_impl.h:694-708` (`secp521r1_ec_pubkey_tweak_add (comparison for pubkey_load order)`) — FND-106429
- `p521/src/ctime_tests.c:171-198` (`run_api_ctime_tests (omits secp521r1_ec_pubkey_tweak_mul)`) — FND-106429
- `p521/include/secp521r1.h:317-328` (`secp521r1_ec_pubkey_tweak_mul declaration`) — FND-106429
- `p521/src/modules/extrakeys/main_impl.h:82-127` (`secp521r1_keypair_tweak_add`) — FND-106428
- `p521/include/secp521r1_extrakeys.h:35-40` (`secp521r1_keypair_tweak_add declaration`) — FND-106428
- `p521/src/p521_impl.h:67-77` (`p521_context_static_ and secp521r1_context_static`) — FND-106428
- `p521/src/p521_impl.h:684-692` (`secp521r1_ec_pubkey_tweak_add_helper`) — FND-106428
- `p521/src/eckey_impl.h:111-122` (`p521_eckey_pubkey_tweak_add`) — FND-106428
- `p521/src/ecmult_impl.h:134-174` (`P521_DEFINE_ECMULT_WNAF and p521_ecmult_wnaf_g`) — FND-106428
- `p521/src/ctime_tests.c:280-284` (`run_api_ctime_tests keypair_tweak_add secret tweak check`) — FND-106428
- `p521/README.md:65-71` (`Constant-time secret paths security highlight`) — FND-106428

## Suggested fix for FND-106429

Call `secp521r1_pubkey_load` before checking `tweak66`, mask invalid scalars with `p521_scalar_cmov(&factor, &p521_scalar_one, !valid)` and `secp256k1_memczero` (matching `secp521r1_ec_pubkey_create`), remove the early zero return in `p521_eckey_pubkey_tweak_mul`, and test `secp521r1_ec_pubkey_tweak_mul` in `ctime_tests.c`.

## Suggested fix for FND-106428

Require a built generator context in `secp521r1_keypair_tweak_add` via `ARG_CHECK(p521_ecmult_gen_context_is_built(&ctx->ecmult_gen_ctx))`, remove the variable-time fallback branch (lines 112-122), document that `secp521r1_context_static` is forbidden in `secp521r1_extrakeys.h`, and cover `secp521r1_context_static` rejection in `ctime_tests.c`.
