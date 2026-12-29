# Recorded evidence — Fix size_t wrap and length overflow in SHA-512 write

Question: Should p521_sha512_write use a subtraction-based buffer-space check and guard its cumulative length counter so oversized inputs cannot overflow the block buffer or corrupt the encoded message length?

## FND-131871 — p521_sha512_write integer wrap causes 1-byte overflow and length loss

- Severity: **low** · Reviews: 3
- Full record: [FND-131871](https://shrincs.review/findings/FND-131871/)

In libsecp521r1's p521_sha512_write, unchecked size_t addition bufsize+len can wrap, skipping buffer flush and causing a 1-byte overflow past hash->buf[127]. Separately, hash->bytes wraps at 2^64 bytes, corrupting SHA-512's 128-bit length encoding. In-tree callers limit impact.

### What is happening

Both additions can wrap with concrete failures. First, adding the input length to the pending buffer size uses unsigned arithmetic without an overflow check; with two bytes buffered and a maximum-size input, the sum wraps to one, skipping the flush, leaving a remainder of one hundred twenty-seven bytes, and copying one byte past the end of the one-hundred-twenty-eight-byte buffer while dropping the buffered prefix. Second, the sixty-four-bit byte counter wraps at two to the sixty-fourth bytes, causing finalization to encode a zero message length.

### Why it matters

Current public one-shot wrappers and small internal callers prevent immediate remote exploitation, so practical risk is low. However, the streaming helper itself has a real out-of-bounds write and length-encoding bug if reused with large or arbitrary-input caller-controlled streaming inputs.
