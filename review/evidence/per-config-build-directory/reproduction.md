# Reproduction — Keep build outputs separate per window-size configuration

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/Makefile`
- `p521/README.md`

## Cited source locations

- `p521/README.md:115-131` (`ECMULT_WINDOW_SIZE build instructions`) — FND-163182
- `p521/src/precomputed_ecmult.h:17-43` (`ECMULT_TABLE_SIZE_G`) — FND-163182
- `p521/src/precompute_ecmult.c:37-83` (`print_table and main`) — FND-163182

## Suggested fix for FND-163182

Keep the objects, generators, generated tables and archive in a separate directory for each build configuration. Document using a fresh directory when changing options until the build does that automatically.
