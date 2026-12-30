# Recorded evidence — Add SHA-512, HMAC-SHA-512 and RFC 6979 retry known-answer tests

Question: Should the SHA-512/HMAC code get direct known-answer and chunked-write tests, including RFC 4231 vectors and RFC 6979 retry transitions?

## FND-180304 — SHA-512 write branch pairs lack boundary vectors

- Severity: **informational** · Reviews: 3
- Full record: [FND-180304](https://shrincs.review/findings/FND-180304/)

Pinned P-521 tests never call p521_sha512_write with zero bytes, lengths 112/127/129/240, or a split sequence crossing the 128-byte boundary. They cover fresh 128-byte key writes and some crossing writes, leaving multi-block loops and nonempty-buffer crossing with residual bytes untested.

### What is happening

This finding is about rbitcoin-org/libsecp521r1, not SHRINCS. Several branch combinations are unexercised: an empty state with len above 128 plus a tail; a nonempty state that fills a block and then enters the full-block loop; multiple full-block iterations; len 0; and nonempty crossing with residual bytes. A regression in these interactions could pass the existing tests.

### Why it matters

Current code agrees with expected one-shot and chunked digests in the examined paths; no wrong digest is shown. Missing vectors leave block-buffer bookkeeping untested at its boundaries, an actionable test-coverage defect at informational level.

## FND-122111 — No RFC 4231 HMAC-SHA-512 tests exist, leaving the key > 128 byte branch unexecuted

- Severity: **informational** · Reviews: 3
- Full record: [FND-122111](https://shrincs.review/findings/FND-122111/)

No test in libsecp521r1 verifies RFC 4231 HMAC-SHA-512 vectors against p521_hmac_sha512_* (sha512.h:33-35). All 7 callers in sha512_impl.h pass 64-byte RFC 6979 keys, so while RFC 6979 A.2.7 indirectly checks size == 64, the size > 128 key-hashing branch (sha512_impl.h:147-154) is never executed.

### What is happening

This is about the `libsecp521r1` HMAC-SHA-512 test suite, not the SHRINCS scheme itself. No test in `p521/src/tests.c`, `p521/src/test_verify.c`, `p521/src/test_link.c`, `p521/src/tests_exhaustive.c`, or `p521/src/ctime_tests.c` calls `p521_hmac_sha512_*` directly or verifies any RFC 4231 HMAC-SHA-512 test vector (Cases 1-7). Although `p521/src/test_link.c` indirectly exercises 64-byte-key calls through RFC 6979 signing, every caller passes a 64-byte key, leaving the key-hashing branch for keys longer than 128 bytes completely unexecuted.

### Why it matters

Today there is no live defect because the code follows RFC 2104 and current callers only pass 64-byte RFC 6979 keys. However, the entire `size > 128` key-hashing branch in `p521/src/sha512_impl.h` (lines 147-154) has zero test coverage, so any regression there or on non-64-byte keys would pass all tests undetected.

## FND-114944 — GRV-076072 audited SHAKE256 instead of pinned SHA-512 RFC6979 retry path

- Severity: **informational** · Reviews: 3
- Full record: [FND-114944](https://shrincs.review/findings/FND-114944/)

GRV-076072 falsely claimed no hashing path has a retry by auditing p521/src/shake256.h instead of pinned p521/src/sha512.h. In libsecp521r1, sha512.h and sha512_impl.h implement an explicit RFC6979 retry transition (K/V update and 64-byte chunking), leaving retry KATs unchecked.

### What is happening

The earlier review inspected the wrong hash family header, checking the thirty-four-line SHAKE256 header instead of the forty-two-line SHA-512 header. The SHA-512 header declares the deterministic nonce generator state, including a retry flag, and its implementation contains an explicit retry branch. Initializing the generator clears the retry flag, each output call emits at most sixty-four bytes per loop and sets the flag, and subsequent calls update the internal key and value state before generating more bytes.

### Why it matters

While this does not show a cryptographic flaw in the library itself, the false no-retry claim leaves the deterministic nonce retry transition and direct internal state test coverage unverified.
