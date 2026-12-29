# Changes and sources — Fix size_t wrap and length overflow in SHA-512 write

The check `bufsize + len` can wrap and skip the flush, writing one byte past `hash->buf[127]`. The `bytes` counter also wraps at 2^64, which corrupts the 128-bit length field. Fix the comparison and either widen the counter or reject inputs that would overflow it.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/sha512_impl.h` | Replace the wrapping addition in the buffer-fill check with a subtraction-based comparison, carry into a high length word, and encode the full 128-bit length in finalize. | [FND-131871](https://shrincs.review/findings/FND-131871/) |
| `p521/src/sha512.h` | Add a high word to the SHA-512 state so the total message length is tracked as a 128-bit value. | [FND-131871](https://shrincs.review/findings/FND-131871/) |