# Reproduction — Guard comb-table allocation size against size_t overflow

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ecmult_gen_compute_table_impl.h`

## Cited source locations

- `src/util.h:335-344` (`util.h`) — FND-129939
- `p521/src/curves/secp521r1.h:10-14` (`secp521r1.h`) — FND-129939
- `p521/src/group.h:13-32` (`group.h`) — FND-129939
- `p521/src/ecmult_gen_compute_table_impl.h:19-28` (`ecmult_gen_compute_table_impl.h`) — FND-129939

## Suggested fix for FND-129939

Add an explicit overflow check before multiplying element counts by element sizes in the allocator, and narrow the review claim to the shipped configurations or 64-bit targets.
