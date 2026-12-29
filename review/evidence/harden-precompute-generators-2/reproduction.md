# Reproduction — Make the table generators safe: explicit output path, error checks and overflow guards

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/Makefile`
- `p521/src/precompute_ecmult.c`
- `p521/src/precompute_ecmult_gen.c`

## Cited source locations

- `p521/src/precompute_ecmult_gen.c:37-56` (`main (default out_path and header comment)`) — FND-120018
- `p521/src/precompute_ecmult.c:50-76` (`main (sibling default out_path src/precomputed_ecmult.c)`) — FND-120018
- `p521/src/precompute_ecmult_gen.c:37-70` (`main`) — FND-142270
- `p521/src/precomputed_ecmult_gen.h:17-42` (`p521_ecmult_gen_prec_table`) — FND-142270
- `p521/src/group_impl.h:16-31` (`p521_ge_const_g`) — FND-142270
- `p521/src/p521_impl.h:97-118` (`p521_selftest`) — FND-142270
- `p521/src/precompute_ecmult.c:18-89` (`print_fe32, print_table, main`) — FND-121136
- `p521/src/precompute_ecmult.c:50-89` (`main: table_size, pre_g/pre_g_261 allocations, NULL gate and line-64 table build`) — FND-136054
- `p521/src/ecmult_compute_table_impl.h:16-49` (`p521_ecmult_compute_table and p521_ecmult_compute_two_tables`) — FND-136054
- `p521/src/precomputed_ecmult.h:17-44` (`ECMULT_WINDOW_SIZE default and bounds, ECMULT_TABLE_SIZE and WINDOW_G`) — FND-136054
- `p521/src/group.h:29-32` (`p521_ge_storage contains two p521_fe_storage values`) — FND-136054
- `p521/src/curves/secp521r1.h:9-38` (`P521_FE_WORDS is 17 for 32-bit storage and 9 for 64-bit storage`) — FND-136054
- `p521/src/field_9x58.h:16-23` (`p521_fe_storage is nine uint64_t words`) — FND-136054
- `p521/src/field_21x25.h:16-23` (`p521_fe_storage is seventeen uint32_t words`) — FND-136054
- `src/assumptions.h:22-27` (`CHAR_BIT assertion and UINT_MAX upper bound`) — FND-136054

## Suggested fix for FND-120018

Require an explicit output-path argument (`if (argc != 2)`) in both `p521/src/precompute_ecmult_gen.c` and `p521/src/precompute_ecmult.c`, and update `p521/Makefile` lines 88–89 to pass `src/precomputed_ecmult.c` and `src/precomputed_ecmult_gen.c` explicitly.

## Suggested fix for FND-142270

Add a preprocessor guard at the top of `p521/src/precompute_ecmult_gen.c` that stops compilation with `#error` whenever `EXHAUSTIVE_TEST_ORDER` is defined, and emit a `STATIC_ASSERT` on `COMB_BLOCKS` and `COMB_POINTS` in the generated table file.

## Suggested fix for FND-121136

Write to a temporary sibling file, check `ferror(fp)` and `fclose(fp) == 0` (freeing buffers, removing the temp file, and returning `1` on any error), and atomically rename the completed file onto `out_path`.

## Suggested fix for FND-136054

Reject `size_t` below 32 bits or check that entry count times entry size does not exceed `SIZE_MAX` before either allocation. A checked product would turn this configuration into an ordinary allocation failure instead of undersized buffers.
