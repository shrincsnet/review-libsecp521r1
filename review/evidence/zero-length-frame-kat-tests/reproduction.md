# Reproduction — Add known-answer tests for zero-length frames in the libp521/v4 tagged hash

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/shake256_impl.h:122-129` (`p521_shake256_v4_write_frame`) — FND-112165
- `p521/src/shake256.h:25-32` (`F(x) definition and write_frame declaration`) — FND-112165
- `p521/src/p521_impl.h:787-797` (`secp521r1_tagged_shake256`) — FND-112165
- `p521/src/test_verify.c:887-893` (`tagged_shake256 NULL/zero-length block`) — FND-112165
- `p521/src/test_verify.c:168-243` (`non-empty HD and Schnorr vector checks`) — FND-112165
- `p521/src/test_verify.c:998-1006` (`MuSig empty-message bound nonce test`) — FND-112165
- `p521/tools/reference.py:166-179` (`_frame and derive`) — FND-112165
- `p521/vectors/roasbeef_packed66/shake256.txt:1-12` (`Roasbeef shake256 vector fields`) — FND-112165

## Suggested fix for FND-112165

Add a known-answer test or vector for zero-length frames: check the empty frame is eight zero bytes, compare its digest with the same call omitting the frame, and cover NULL and non-NULL zero-length pointers for tag and message.
