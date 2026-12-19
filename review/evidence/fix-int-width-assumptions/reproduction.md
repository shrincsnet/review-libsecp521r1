# Reproduction — Use fixed-width and size_t types where 16-bit int breaks HD index and table sizes

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_hd.h`
- `p521/src/ecmult_compute_table_impl.h`
- `p521/src/modules/hd/main_impl.h`
- `p521/src/precompute_ecmult.c`
- `p521/src/test_verify.c`

## Cited source locations

- `p521/include/secp521r1_hd.h:14-55` (`SECP521R1_HD_HARDENED_BIT, secp521r1_hd_derive_priv, secp521r1_hd_derive_pub`) — FND-116375
- `p521/src/modules/hd/main_impl.h:139-228` (`secp521r1_hd_derive_priv and secp521r1_hd_derive_pub`) — FND-116375
- `p521/src/test_verify.c:195-220` (`HD test calls with (unsigned int)SECP521R1_HD_HARDENED_BIT`) — FND-116375
- `src/assumptions.h:23-27` (`UINT_MAX <= UINT32_MAX assumption`) — FND-116375
- `p521/src/ecmult_compute_table_impl.h:16-35` (`p521_ecmult_compute_table`) — FND-116708
- `p521/src/precompute_ecmult.c:37-83` (`print_table, main`) — FND-116708
- `p521/src/precomputed_ecmult.h:17-24` (`ECMULT_WINDOW_SIZE, ECMULT_TABLE_SIZE`) — FND-116708
- `src/assumptions.h:23-27` (`UINT_MAX <= UINT32_MAX`) — FND-116708

## Suggested fix for FND-116375

Change `index` in `secp521r1_hd_derive_priv` and `secp521r1_hd_derive_pub` to `uint32_t` (including `<stdint.h>` in `secp521r1_hd.h`), or assert `UINT_MAX >= UINT32_MAX` in `src/assumptions.h`.

## Suggested fix for FND-116708

Restore upstream `size_t` types for `ECMULT_TABLE_SIZE`, `table_size`, loop indices, and `print_table`'s `size` in `p521/src/precomputed_ecmult.h`, `p521/src/ecmult_compute_table_impl.h`, and `p521/src/precompute_ecmult.c`, printing array bounds with `%lu` and `(unsigned long)`.
