# Reproduction — Add SHAKE256 known-answer vectors for 16, 32 and 64-byte outputs

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/shake256_impl.h:131-147` — FND-387660
- `p521/vectors/roasbeef_packed66/shake256.txt:1-12` — FND-387660

## Suggested fix for FND-387660

Add known-answer vectors in `shake256.txt` (and a unit test for `secp521r1_tagged_shake256`) explicitly pinning 16-, 32-, and 64-byte outputs so any declared-versus-squeezed length drift fails CI immediately.
