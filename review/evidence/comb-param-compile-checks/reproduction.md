# Reproduction — Reject comb table parameters that do not match the shipped precomputed table

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/precompute_ecmult_gen.c`
- `p521/src/precomputed_ecmult_gen.c`
- `p521/src/precomputed_ecmult_gen.h`

## Cited source locations

- `p521/src/precomputed_ecmult_gen.h:17-42` (`COMB_BLOCKS / COMB_TEETH defaults and COMB_RANGE, COMB_SPACING, COMB_BITS, COMB_POINTS derivation`) — FND-126195
- `p521/src/ecmult_gen_impl.h:33-112` (`p521_ecmult_gen_scalar_diff, p521_ecmult_gen`) — FND-126195
- `p521/src/precompute_ecmult_gen.c:41-43` (`main (generator passing COMB_BLOCKS, COMB_TEETH, COMB_SPACING to p521_ecmult_gen_compute_table)`) — FND-126195
- `p521/src/ecmult_gen.h:89-109` (`upstream #error sanity checks absent from the p521 port`) — FND-126195
- `p521/src/precomputed_ecmult_gen.h:29-41` (`COMB_BLOCKS; COMB_TEETH; COMB_RANGE; COMB_SPACING; COMB_BITS; COMB_POINTS`) — FND-174567
- `p521/src/precomputed_ecmult_gen.c:1-382` (`p521_ecmult_gen_prec_table`) — FND-174567
- `p521/src/ecmult_gen_impl.h:50-100` (`p521_ecmult_gen`) — FND-174567
- `p521/src/ecmult_gen_compute_table_impl.h:17-76` (`p521_ecmult_gen_compute_table`) — FND-174567
- `p521/src/group_impl.h:848-857` (`p521_ge_impl_from_storage; p521_ge_from_storage`) — FND-174567

## Suggested fix for FND-126195

Port the `#error` checks from `src/ecmult_gen.h` lines 89-98 into `precomputed_ecmult_gen.h`: `COMB_BLOCKS` in [1, 256], `COMB_TEETH` in [1, 8], capacity at least 521 bits. Add an `#error` in `precompute_ecmult_gen.c` unless the table was generated for the configured values.

## Suggested fix for FND-174567

Add a preprocessor check rejecting `COMB_BLOCKS != 11` or `COMB_TEETH != 6` unless the table is regenerated, or have the generator emit a static assertion tying table dimensions to the macros.
