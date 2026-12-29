# Reproduction — Guard ecmult_gen comb table allocation against size_t overflow

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_gen_compute_table_impl.h`

## Cited source locations

- `p521/src/ecmult_gen_compute_table_impl.h:17-77` (`p521_ecmult_gen_compute_table`) — FND-158931
- `p521/src/precompute_ecmult_gen.c:37-74` (`main`) — FND-158931
- `p521/src/precomputed_ecmult_gen.h:17-42` (`COMB_BLOCKS, COMB_TEETH, COMB_POINTS`) — FND-158931
- `p521/src/group.h:13-32` (`p521_ge, p521_gej, p521_ge_storage`) — FND-158931
- `p521/src/field_21x25.h:16-23` (`p521_fe, p521_fe_storage`) — FND-158931
- `src/assumptions.h:22-27` (`CHAR_BIT, UINT_MAX`) — FND-158931

## Suggested fix for FND-158931

Guard `total <= SIZE_MAX / sizeof(p521_gej)` before allocating `vs` (and `va`), or assert `SIZE_MAX >= UINT32_MAX` in `src/assumptions.h`.
