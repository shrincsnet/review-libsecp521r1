# Reproduction — Fix table-generator limb formatting, array indexing, tooth bound and OOM leak

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/precompute_ecmult.c`
- `p521/src/precompute_ecmult_gen.c`
- `p521/src/precomputed_ecmult_gen.h`
- `p521/src/tests_exhaustive_order_impl.h`

## Cited source locations

- `p521/src/precompute_ecmult_gen.c:32` (`precompute_ecmult_gen.c`) — FND-115624
- `src/assumptions.h:23-27` (`assumptions.h`) — FND-115624
- `p521/src/scalar_impl.h:1-50` (`scalar_impl.h`) — FND-115624
- `src/util.h:1-50` (`util.h`) — FND-115624
- `p521/src/precompute_ecmult_gen.c:37-69` (`main (table[COMB_BLOCKS][COMB_POINTS] and &table[0][0] call)`) — FND-116124
- `p521/src/ecmult_gen_compute_table_impl.h:17-77` (`p521_ecmult_gen_compute_table`) — FND-116124
- `p521/src/precomputed_ecmult_gen.h:17-42` (`COMB_BLOCKS, COMB_TEETH, COMB_POINTS, p521_ecmult_gen_prec_table`) — FND-116124
- `p521/src/tests_exhaustive_order_impl.h:375-380` (`p521_ecmult_gen_compute_table(&p521_ecmult_gen_prec_table[0][0], ...)`) — FND-116124
- `p521/src/group.h:29-32` (`p521_ge_storage`) — FND-116124
- `p521/src/field_9x58.h:21-23` (`p521_fe_storage (9x58)`) — FND-116124
- `p521/src/field_21x25.h:21-23` (`p521_fe_storage (21x25)`) — FND-116124
- `p521/src/precomputed_ecmult_gen.h:32-34` (`precomputed_ecmult_gen.h`) — FND-115372
- `p521/src/ecmult_gen_compute_table_impl.h:26` (`ecmult_gen_compute_table_impl.h`) — FND-115372
- `src/util.h:168-172` (`util.h`) — FND-115372
- `p521/src/ecmult_gen_impl.h:74-82` (`ecmult_gen_impl.h`) — FND-115372
- `p521/src/precompute_ecmult.c:50-89` (`main`) — FND-113772

## Suggested fix for FND-115624

Format the limbs directly using the standard thirty-two-bit hexadecimal macro without casting to unsigned int, or add a compile-time check requiring unsigned int to be at least thirty-two bits wide.

## Suggested fix for FND-116124

Declare a flat 1D array `p521_ge_storage table[COMB_BLOCKS * COMB_POINTS]` (or `checked_malloc`, matching upstream) in `precompute_ecmult_gen.c` and index `table[b * COMB_POINTS + p]`. In `tests_exhaustive_order_impl.h`, compute into a 1D buffer and copy row-by-row into `p521_ecmult_gen_prec_table[b][p]`.

## Suggested fix for FND-115372

Add a preprocessor error guard in the P-521 precomputed generator header rejecting any teeth value outside one through eight, matching the guard already present in the root header.

## Suggested fix for FND-113772

Add free(pre_g) and free(pre_g_261) before the return at line 61,
matching the file-open failure path three lines below. No
condition is needed because free(NULL) does nothing.
