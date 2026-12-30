# Reproduction — Fix public header comments for HD, tagged SHAKE, selftest and Windows linking

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/README.md`
- `p521/include/secp521r1.h`
- `p521/include/secp521r1_hd.h`

## Cited source locations

- `p521/include/secp521r1_hd.h:64-69` (`secp521r1_hd_xpriv_seckey comment and prototype`) — FND-158262
- `p521/src/modules/hd/main_impl.h:257-273` (`secp521r1_hd_xpriv_seckey`) — FND-158262
- `p521/src/modules/hd/main_impl.h:288-304` (`secp521r1_hd_xpriv_serialize`) — FND-158262
- `p521/include/secp521r1_hd.h:16-19` (`secp521r1_hd_xpriv struct definition`) — FND-158262
- `p521/src/modules/hd/main_impl.h:11-21` (`146-byte extended key layout comment`) — FND-158262
- `p521/doc/hd.md:21-24` (`Extended key binary encoding (146 bytes)`) — FND-158262
- `p521/src/test_verify.c:176-212` (`test_roasbeef_vectors HD checks`) — FND-158262
- `p521/include/secp521r1.h:341-352` (`secp521r1_tagged_shake256 comment and declaration`) — FND-251864
- `p521/src/p521_impl.h:787-798` (`secp521r1_tagged_shake256`) — FND-251864
- `p521/src/shake256.h:25-32` (`F(x) framing definition and v4_init declaration`) — FND-251864
- `p521/src/shake256_impl.h:82-93` (`p521_shake256_write counted absorb loop`) — FND-251864
- `p521/src/shake256_impl.h:122-141` (`p521_shake256_v4_write_frame and p521_shake256_v4_init`) — FND-251864
- `p521/src/test_verify.c:887-893` (`tagged_shake256 example calls (L892)`) — FND-251864
- `p521/include/secp521r1.h:132-134` (`selftest and context_static declarations with no comments`) — FND-186658
- `p521/README.md:43-49` (`public headers table mentions selftest only by name`) — FND-186658
- `p521/src/p521_impl.h:67-151` (`context_static definition and selftest call sites`) — FND-186658
- `src/script/p521.cpp:13-33` (`P521Selftest comment attributing requirement to library`) — FND-186658
- `src/secp521r1/p521/include/secp521r1.h:132-134` (`subtree header identical bare declarations`) — FND-186658
- `p521/include/secp521r1.h:31-49` (`SECP521R1_API`) — FND-125514
- `p521/README.md:76-90` (`Build, Test & Benchmark`) — FND-125514

## Suggested fix for FND-158262

Change the comment to say only that the function extracts the 66-byte secret key from an xpriv, or add a separate chaincode output parameter to a future function. The existing 146-byte serializer already exposes the chaincode at bytes 16 to 79.

## Suggested fix for FND-251864

Add one sentence beside the declaration: tag and msg are byte strings of exactly taglen and msglen bytes; zero bytes inside that count are ordinary data; a caller intending a C string literal's contents should pass its byte count excluding the automatic terminator (use sizeof(literal) - 1, not sizeof(literal)).

## Suggested fix for FND-186658

Document in secp521r1.h that static-context callers should call secp521r1_selftest before first use, summarize what it checks, repeat the note in the README and vendored header, or correct the consumer comment.

## Suggested fix for FND-125514

Restore the comment from the libsecp256k1 header next to the `SECP521R1_STATIC` test, and add a line to the
README's build section saying that Windows clients of libsecp521r1.a must compile with
`-DSECP521R1_STATIC`.
