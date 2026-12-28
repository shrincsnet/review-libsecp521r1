# Reproduction — Use a branchless equality mask in the ecmult_gen and ecmult_const table scans

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/README.md`
- `p521/src/ecmult_const_impl.h`
- `p521/src/ecmult_gen_impl.h`

## Cited source locations

- `p521/src/ecmult_gen_impl.h:81-94` (`p521_ecmult_gen`) — FND-173549
- `p521/src/ecmult_const_impl.h:41-58` (`p521_ecmult_const_table_get`) — FND-173549
- `p521/src/field_21x25_impl.h:262-323` (`p521_fe_impl_cmov and p521_fe_storage_cmov`) — FND-173549
- `p521/README.md:62-71` — FND-173549
- `p521/src/ecmult_gen_impl.h:81-94` (`p521_ecmult_gen`) — FND-173690
- `p521/src/ecmult_const_impl.h:41-58` (`p521_ecmult_const_table_get`) — FND-173690
- `p521/src/field_21x25_impl.h:262-323` (`p521_fe_impl_cmov and p521_fe_storage_cmov`) — FND-173690
- `p521/README.md:62-71` — FND-173690
- `p521/src/ecmult_gen_impl.h:81-93` (`p521_ecmult_gen`) — FND-146451
- `p521/src/group_impl.h:858-861` (`p521_ge_storage_cmov`) — FND-146451
- `p521/src/field_21x25_impl.h:312-323` (`p521_fe_storage_cmov (21x25)`) — FND-146451
- `p521/src/field_9x58_impl.h:359-370` (`p521_fe_storage_cmov (9x58)`) — FND-146451
- `p521/src/precomputed_ecmult_gen.h:29-41` (`COMB_BLOCKS / COMB_TEETH / COMB_SPACING / COMB_POINTS`) — FND-146451
- `p521/README.md:65-71` (`Constant-time secret paths claim`) — FND-146451
- `p521/src/ecmult_gen_impl.h:81-94` (`p521_ecmult_gen`) — FND-154601
- `p521/src/ecmult_const_impl.h:41-58` (`p521_ecmult_const_table_get`) — FND-154601
- `p521/src/field_21x25_impl.h:262-272` (`p521_fe_impl_cmov`) — FND-154601

## Suggested fix for FND-173549

Replace `index == abs` and `(int)(m == index)` with a branchless bit-folding mask computed before or behind a volatile barrier (such as `1U ^ (((d | (0U - d)) >> 31))` for `d = m ^ index`), or require `-mcmov` on OpenRISC builds.

## Suggested fix for FND-173690

Replace `index == abs` and `(int)(m == index)` with a branchless bit-folding mask computed before or behind a volatile barrier (such as `1U ^ (((d | (0U - d)) >> 31))` for `d = m ^ index`).

## Suggested fix for FND-146451

Replace bare `index == abs` at `p521/src/ecmult_gen_impl.h:87` with a pre-comparison constant-time equality helper that barriers `index ^ abs` before arithmetic zero-testing. Compile-only checks confirm zero `bc` branches on `powerpc-linux-gnu -Os` and `-mcpu=7400 -O2`.

## Suggested fix for FND-154601

Replace the raw C equality comparisons in both table scans with a branchless arithmetic zero-test helper that folds the difference through a volatile barrier before forming the zero-or-one selection flag, so the compiler never materializes a single-bit comparison predicate on architectures lacking conditional-move instructions.
