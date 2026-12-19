# Recorded evidence — Add known-answer tests for zero-length frames in the libp521/v4 tagged hash

Question: Should the test suite verify that a zero-length frame is encoded as eight zero bytes and hashes differently from an omitted frame, for both NULL and non-NULL zero-length pointers?

## FND-112165 — Zero-length libp521/v4 frames are never checked against expected digests or omitted frames

- Severity: **informational** · Reviews: 3
- Full record: [FND-112165](https://shrincs.review/findings/FND-112165/)

At libsecp521r1 commit 5576d1da, tests reach zero-length frames only with NULL pointers through the public tagged hash, and no test compares the digest: nothing distinguishes eight zero bytes from an omitted frame or covers a non-NULL zero-length input.

### What is happening

This is not about SHRINCS itself; it concerns tests for the libp521/v4 SHAKE256 framing. The tests reach zero-length frames with NULL data through tagged_shake256 checks at test_verify.c lines 890-892, but those checks assert only return success and never inspect the output buffer. No test calls the public tagged hash with a non-NULL zero-length tag or message, and no vector contains a zero-length frame. Nothing compares an empty-frame digest with an omitted-frame digest or an expected value, so a change that skipped the 8-byte length for zero-length input would still pass.

### Why it matters

The length frame separates an empty frame from an omitted frame and prevents one empty part from being confused with no part. Leaving that untested lets a framing regression pass, and implementers get no known-answer example for an empty part.
