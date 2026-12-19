# Changes and sources — Add known-answer tests for zero-length frames in the libp521/v4 tagged hash

Today zero-length frames are only exercised with NULL pointers through the public tagged hash, and no test compares digests. Nothing distinguishes an empty frame (eight zero bytes) from an omitted frame, and non-NULL zero-length inputs are not covered. Adding a known-answer test closes this gap without changing production code.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds a stand-alone SHAKE256 reference and a test that checks zero-length tag/message frames (NULL and non-NULL pointers) against explicitly framed digests and against omitted-frame digests. | [FND-112165](https://shrincs.review/findings/FND-112165/) |