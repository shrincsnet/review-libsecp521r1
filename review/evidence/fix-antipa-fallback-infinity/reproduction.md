# Reproduction — Handle infinity entries in global-Z table normalization for the Antipa fallback

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/group_impl.h`

## Cited source locations

- `p521/src/ecmult_impl.h:436-456` (`ecmult_impl.h`) — FND-143336
- `p521/src/group_impl.h:190-227` (`group_impl.h`) — FND-143336
- `p521/src/precomputed_ecmult.h:24` (`precomputed_ecmult.h`) — FND-143336
- `p521/src/curves/p521_exhaustive_groups.h:44-49` (`p521_exhaustive_groups.h`) — FND-143336

## Suggested fix for FND-143336

Skip infinity entries inside the global-Z table normalization loop, or avoid calling global-Z normalization on tables that may contain points at infinity.
