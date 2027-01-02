# Reproduction — Make reference.py check_all robust under python3 -O

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/tools/reference.py`
- `p521/tools/test_reference_optimize.py`

## Cited source locations

- `p521/tools/reference.py:371-488` (`check_all`) — FND-389147

## Suggested fix for FND-389147

Replace the asserts in check_all with explicit comparisons that raise or sys.exit(1), or refuse to run when sys.flags.optimize is set.
