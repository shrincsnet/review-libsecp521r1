# Reproduction — Guard Strauss batch point count against 32-bit size_t overflow

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_impl.h`

## Cited source locations

- `p521/src/ecmult_impl.h:524-589` (`P521_ECMULT_MAX_POINTS_PER_BATCH and p521_ecmult_strauss_batch scratch allocations`) — FND-134535
- `p521/src/precomputed_ecmult.h:24` (`ECMULT_TABLE_SIZE(w) macro`) — FND-134535
- `p521/src/field_21x25.h:16-19` (`32-bit 21x25 p521_fe struct (84 bytes without verify fields)`) — FND-134535
- `p521/src/group.h:13-17` (`p521_ge struct (two p521_fe plus int infinity)`) — FND-134535

## Suggested fix for FND-134535

Guard the chunk count against the maximum unsigned size divided by the per-point table byte size, or derive the batch cap from that quotient so wraparound is impossible on 32-bit targets.
