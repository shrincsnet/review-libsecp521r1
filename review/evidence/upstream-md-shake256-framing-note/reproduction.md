# Reproduction — Document the SHAKE256 framing source in UPSTREAM.md

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/UPSTREAM.md`

## Cited source locations

- `p521/UPSTREAM.md:4-41` — FND-164250
- `p521/README.md:138-148` — FND-164250
- `p521/src/sha512.h:12-26` — FND-164250
- `p521/src/sha512_impl.h:14-248` — FND-164250
- `p521/src/shake256.h:12-32` — FND-164250
- `p521/src/shake256_impl.h:14-147` — FND-164250
- `p521/src/p521_impl.h:89-115` — FND-164250
- `p521/src/modules/hd/main_impl.h:47-73` — FND-164250
- `p521/tools/reference.py:391-412` — FND-164250
- `p521/vectors/roasbeef_packed66/shake256.txt:1-1` — FND-164250

## Suggested fix for FND-164250

Keep both file identifiers for the rebase check. Add a note under the two rows distinguishing the shared structure from the hash algorithms and pointing to the libp521/v4 framing and master example credited in p521/README.md.
