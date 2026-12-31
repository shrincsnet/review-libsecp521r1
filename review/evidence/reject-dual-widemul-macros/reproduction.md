# Reproduction — Reject builds that define both INT128 and INT64 wide-multiply macros

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field.h`

## Cited source locations

- `p521/src/curves/secp521r1.h:9-38` — FND-354243
- `p521/src/field_9x58.h:12-23` — FND-354243
- `p521/src/field.h:28-34` — FND-354243
- `p521/src/field_impl.h:13-19` — FND-354243
- `p521/src/field_9x58_impl.h:12-14` — FND-354243
- `p521/src/modinv64.h:13-21` — FND-354243
- `src/util.h:315-344` — FND-354243
- `p521/src/curves/secp521r1_field_mul.h:5-15` — FND-354243
- `p521/src/group.h:29-32` — FND-354243
- `p521/src/precomputed_ecmult.h:42-43` — FND-354243

## Suggested fix for FND-354243

Add an exclusive check in p521/src/field.h and p521/src/curves/secp521r1.h, or in their shared generator, that rejects translation units where both SECP256K1_WIDEMUL_INT128 and SECP256K1_WIDEMUL_INT64 are defined, and align the INT64 and INT128 test order across both headers.
