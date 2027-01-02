# Reproduction — Reject oversized iteration counts in the core arithmetic test runner

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`

## Cited source locations

- `p521/src/tests.c:648-662` (`main g_count iteration count`) — FND-385564

## Suggested fix for FND-385564

Reject counts above INT_MAX/8 (or parse with strtol and check the range), or use a wider unsigned loop counter.
