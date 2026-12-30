# Reproduction — Enforce expected byte lengths for generated test vectors

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`
- `p521/tools/gen_moduledata.py`

## Cited source locations

- `p521/vectors/roasbeef_packed66/shake256.txt:1` (`master vector (260 hex chars, 130 bytes)`) — FND-122913
- `p521/vectors/roasbeef_packed66/hd.txt:1-6` (`hd/master.input (262 hex chars, 131 bytes)`) — FND-122913
- `p521/src/testdata/roasbeef_vectors.h:6-16` (`p521_rv_shake_master[130]`) — FND-122913
- `p521/src/test_verify.c:176-185` (`test_roasbeef_vectors fixed-offset memcmp reads`) — FND-122913

## Suggested fix for FND-122913

Enforce expected byte lengths per key in `gen_moduledata.py` or add compile-time `sizeof(p521_rv_shake_master) == 130` assertions in `test_verify.c`, and supersede the earlier record.
