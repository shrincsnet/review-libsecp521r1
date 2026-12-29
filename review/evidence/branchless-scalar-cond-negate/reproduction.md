# Reproduction — Compute the p521_scalar_cond_negate sign without a comparison

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ctime_tests.c`
- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:537-544` (`p521_scalar_cond_negate`) — FND-119695
- `p521/src/ctime_tests.c:92-102` — FND-119695
- `p521/src/scalar.h:46-46` (`p521_scalar_cond_negate`) — FND-119695
- `p521/src/scalar_impl.h:537-544` (`p521_scalar_cond_negate`) — FND-120127
- `p521/src/ctime_tests.c:92-114` (`run_field_scalar_group_ctime_tests`) — FND-120127
- `p521/README.md:65-84` (`Constant-time secret paths`) — FND-120127

## Suggested fix for FND-119695

Compute the sign without a comparison: for a flag of 0 or 1, one minus twice the flag. With
that line changed in a copy, make check-ctime passes at -O0 and -Og and the -Os code has no
jump.

## Suggested fix for FND-120127

Return `1 - 2 * flag`, which needs no comparison; with that one-line change the harness passes at `-O0` and
`-Og`. Alternatively, state that secret-handling builds need `-O1` or higher.
