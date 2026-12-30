# Reproduction — Fix exhaustive tests: alignment-dependent scratch size and missing small-group key check

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/eckey_impl.h`
- `p521/src/tests_exhaustive.c`
- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/tests_exhaustive.c:105-118` (`test_ecmult_multi_scratch`) — FND-268324
- `p521/src/ecmult_impl.h:526-552` (`p521_strauss_per_point_bytes and p521_strauss_max_points`) — FND-268324
- `src/scratch_impl.h:64-77` (`secp256k1_scratch_max_allocation`) — FND-268324
- `src/util.h:182-189` (`ALIGNMENT`) — FND-268324
- `p521/src/tests_exhaustive_order_impl.h:8-11` (`EXHAUSTIVE_TEST_ORDER suite header comment`) — FND-328964
- `p521/src/curves/p521_exhaustive_groups.h:5-60` (`P521_EXHAUSTIVE_B_LIMBS, P521_EXHAUSTIVE_GX_LIMBS, P521_EXHAUSTIVE_GY_LIMBS`) — FND-328964
- `p521/src/p521_impl.h:259-290` (`secp521r1_pubkey_load, secp521r1_ec_pubkey_parse`) — FND-328964
- `p521/src/eckey_impl.h:23-80` (`p521_eckey_pubkey_parse_packed, p521_eckey_pubkey_parse`) — FND-328964
- `p521/src/group_impl.h:290-353` (`p521_ge_impl_set_xo_var, p521_ge_impl_is_valid_var`) — FND-328964
- `p521/src/scalar_low_impl.h:33-36` (`p521_scalar_set_int`) — FND-328964
- `p521/UPSTREAM.md:1-53` (`base commit 813a75e and adapted-file table`) — FND-328964
- `p521/src/tests_exhaustive_order_impl.h:386-399` (`subgroup enumeration in main`) — FND-328964
- `src/secp521r1/p521/src/p521_impl.h:288-307` (`secp521r1_ec_pubkey_parse (vendored copy)`) — FND-328964

## Suggested fix for FND-268324

Replace `16` with `(ALIGNMENT - 1)` in `chunk3_size` and `full_size` at `p521/src/tests_exhaustive.c`, lines 109-110; `ALIGNMENT` is already in scope via `src/util.h`.

## Suggested fix for FND-328964

Port upstream's small-order group test into the P-521 group code and call it from key parsing, as upstream does, and reword the suite comment to say that the generators, not the curves, have prime order.
