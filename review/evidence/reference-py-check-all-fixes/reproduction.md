# Reproduction — Fix reference.py self-checks and complete vector coverage

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/tools/reference.py`

## Cited source locations

- `p521/tools/reference.py:409-490` (`check_all partial shake256.txt check and missing hd.txt validation`) — FND-154124
- `p521/vectors/roasbeef_packed66/shake256.txt:1-12` (`12 shake256.txt vector entries (6 unchecked by reference.py)`) — FND-154124
- `p521/vectors/roasbeef_packed66/hd.txt:1-18` (`18 hd.txt vector entries (0 checked by reference.py)`) — FND-154124
- `p521/tools/reference.py:75-82` (`point_mul`) — FND-354463
- `p521/tools/reference.py:371-396` (`check_all`) — FND-354463
- `p521/tools/verify_safegcd_bound.py:31-35` (`P521_N`) — FND-354463
- `p521/src/curves/secp521r1.h:19-65` (`order-derived macros, including P521_SC_N`) — FND-354463
- `p521/tools/gen_curve.py:99-117` (`emit_secp521r1_h, order input and assertions`) — FND-354463

## Suggested fix for FND-154124

In `p521/tools/reference.py` `check_all`, verify all 6 remaining MuSig2 entries in `shake256.txt` and add a full check block for all 18 entries of `hd.txt` (including `hd/id`, 130-byte `stream`, 66-byte `scalar`, and 146-byte extended key serializations).

## Suggested fix for FND-354463

Assert that `point_add(point_mul(G, N - 1), G)` is `None`. `N - 1` is unchanged by the reduction, so the multiplication really runs. The existing bit-length assertion then excludes larger multiples of the order.
