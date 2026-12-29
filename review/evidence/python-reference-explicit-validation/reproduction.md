# Reproduction — Replace bare assert with explicit exceptions in the Python reference

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/tools/reference.py`

## Cited source locations

- `p521/tools/reference.py:57-321` — FND-306681

## Suggested fix for FND-306681

Replace the bare `assert` checks at lines 190, 276, 298, 300, 311, 316, and 320 of `p521/tools/reference.py` with explicit `if ...: raise ValueError(...)` guards.
