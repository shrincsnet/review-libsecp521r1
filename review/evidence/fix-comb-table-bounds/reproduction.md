# Reproduction — Fix out-of-bounds comb table writes and guard COMB_TEETH range

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/precompute_ecmult_gen.c`
- `p521/src/precomputed_ecmult_gen.h`
- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/ecmult_gen_compute_table_impl.h:17-74` (`p521_ecmult_gen_compute_table`) — FND-116527
- `p521/src/precompute_ecmult_gen.c:41-43` (`main (&table[0][0] call)`) — FND-116527
- `p521/src/tests_exhaustive_order_impl.h:379` (`main (&p521_ecmult_gen_prec_table[0][0] call)`) — FND-116527
- `p521/src/precomputed_ecmult_gen.h:20-42` (`COMB_BLOCKS, COMB_TEETH, COMB_POINTS`) — FND-116527
- `src/util.h:167-172` (`VERIFY_CHECK`) — FND-116527

## Suggested fix for FND-116527

Correct the archived record to acknowledge both the inner-array flat-write violation on `&arr[0][0]` and the missing compile-time `COMB_TEETH` range guard in `precomputed_ecmult_gen.h`, narrowing its valid result to the macro identity `COMB_POINTS == 1 << (COMB_TEETH - 1)` and reader masking.
