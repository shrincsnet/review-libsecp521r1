# Reproduction — Make the table_get index comparison branch-free across compilers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_const_impl.h`

## Cited source locations

- `p521/src/ecmult_const_impl.h:41-98` (`p521_ecmult_const_table_get and p521_ecmult_const`) — FND-174309
- `p521/src/field_21x25_impl.h:262-272` (`p521_fe_impl_cmov`) — FND-174309
- `p521/README.md:62-71` — FND-174309
- `p521/src/ecmult_const_impl.h:41-58` (`p521_ecmult_const_table_get`) — FND-146763
- `p521/src/ecmult_const_impl.h:77-115` (`p521_ecmult_const`) — FND-146763
- `p521/src/field_21x25_impl.h:262-272` (`p521_fe_impl_cmov (21x25)`) — FND-146763
- `p521/src/field_9x58_impl.h:339-349` (`p521_fe_impl_cmov (9x58)`) — FND-146763
- `p521/src/ctime_tests.c:131-139` (`ecmult_const Valgrind ctime_tests block`) — FND-146763
- `p521/README.md:65-71` (`Constant-time secret paths claim`) — FND-146763

## Suggested fix for FND-174309

Compute the equality flag using branchless bitwise arithmetic behind a compiler optimization barrier (for example, deriving a zero/all-ones mask from `diff = m ^ index` with `volatile` or an empty inline-assembly barrier before converting to `{0, 1}`) instead of an unbarriered C `==` comparison.

## Suggested fix for FND-146763

Replace bare `(int)(m == index)` at `p521/src/ecmult_const_impl.h:52-53` with a pre-comparison constant-time equality helper that barriers `m ^ index` before arithmetic zero-testing. Compile-only checks confirm zero `bc` branches at `-O2`, `-O3`, and `-Os` on default 32-bit PowerPC.
