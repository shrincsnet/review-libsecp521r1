# Changes and sources — Add SHA-512, HMAC-SHA-512 and RFC 6979 retry known-answer tests

The SHA-512 write path is untested at several block boundaries. The HMAC key >128-byte branch is never executed, and the RFC 6979 retry transition has no direct vectors. Add vectors that cover these paths.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Adds SHA-512 empty/abc known answers and one-shot vs. split-write comparisons across the 128-byte block boundary, including nonempty starting remainders and byte-count checks. | [FND-180304](https://shrincs.review/findings/FND-180304/) |
| `p521/src/tests.c` | Adds direct HMAC-SHA-512 tests with RFC 4231 cases 1-2, chunked writes, and keys of 128/129/131/200 bytes checked against the hash-the-key-first definition. | [FND-122111](https://shrincs.review/findings/FND-122111/) |
| `p521/src/tests.c` | Adds RFC 6979 generator tests comparing K/V state, 130-byte multi-chunk output and the retry transition against a reference built from the HMAC primitive. | [FND-114944](https://shrincs.review/findings/FND-114944/) |