# Reproduction — Normalize comparison results to 0/1 before they reach cmov mask arithmetic

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_const_impl.h`
- `p521/src/field_21x25_impl.h`
- `p521/src/field_9x58_impl.h`
- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/ecmult_const_impl.h:41-58` (`p521_ecmult_const_table_get`) — FND-358552
- `p521/src/ecmult_const_impl.h:51-54` (`p521_ecmult_const_table_get scan`) — FND-358552
- `p521/src/field_21x25_impl.h:262-272` (`p521_fe_impl_cmov`) — FND-358552
- `p521/src/field_9x58_impl.h:339-349` (`p521_fe_impl_cmov`) — FND-358552
- `p521/src/scalar_impl.h:510-521` (`p521_scalar_is_high`) — FND-357452
- `p521/src/scalar_impl.h:537-545` (`p521_scalar_cond_negate`) — FND-357452
- `p521/src/scalar_impl.h:555-566` (`p521_scalar_cmov`) — FND-357452
- `p521/src/scalar_impl.h:486-494` (`p521_scalar_is_zero`) — FND-357452
- `p521/src/scalar.h:40-48` (`scalar helper declarations`) — FND-357452

## Suggested fix for FND-358552

Normalise the flag to 0/1 before the cmov mask arithmetic (for example
(flag & 1) or a volatile 0/1 value), or fix the backend to emit 1 for a true
comparison.

## Suggested fix for FND-357452

Do not pass a comparison result into cmov's mask arithmetic without
normalising it (bool to 0/1), or fix the backend to emit 0/1; using
(int)!!x gives the same Scc output, while (x != 0) & 1 forces 0/1.
