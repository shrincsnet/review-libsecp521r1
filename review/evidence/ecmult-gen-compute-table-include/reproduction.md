# Reproduction — Add missing scalar_impl.h include to ecmult_gen_compute_table_impl.h

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_gen_compute_table_impl.h`

## Cited source locations

- `p521/src/ecmult_gen_compute_table_impl.h:7-13` (`include guard and four includes omitting scalar_impl.h`) — FND-113631
- `p521/src/ecmult_gen_compute_table_impl.h:30-43` (`p521_scalar half_one, p521_scalar_half and p521_scalar_get_bits_var uses`) — FND-113631
- `p521/src/ecmult_gen_compute_table.h:10-12` (`include group.h and compute_table declaration`) — FND-113631
- `p521/src/group.h:10-36` (`include field.h and define p521_ge/p521_gej/p521_ge_storage`) — FND-113631
- `p521/src/scalar.h:10-30` (`include util.h/curves and declare p521_scalar and scalar functions`) — FND-113631
- `p521/src/precompute_ecmult_gen.c:7-15` (`in-tree includer precedes compute_table impl with scalar_impl.h`) — FND-113631
- `p521/src/tests_exhaustive_order_impl.h:23-29` (`in-tree includer precedes compute_table impl with p521_impl.h`) — FND-113631
- `p521/src/p521_impl.h:18-28` (`p521_impl includes scalar_impl.h before ecmult/ecmult_gen`) — FND-113631

## Suggested fix for FND-113631

Add `#include "scalar_impl.h"` to `p521/src/ecmult_gen_compute_table_impl.h` after `field_impl.h`, matching upstream `src/ecmult_gen_compute_table_impl.h`, so the scalar type and functions are always declared before line 34.
