# Reproduction — Add SHA-512, HMAC-SHA-512 and RFC 6979 retry known-answer tests

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`

## Cited source locations

- `p521/src/sha512_impl.h:93-112` (`p521_sha512_write three branch regions`) — FND-180304
- `p521/src/sha512_impl.h:114-135` (`p521_sha512_finalize padding and length writes`) — FND-180304
- `p521/src/sha512_impl.h:141-175` (`HMAC initialize/finalize 128 and 64 byte writes`) — FND-180304
- `p521/src/p521_impl.h:89-118` (`p521_selftest_passes 3-byte SHA-512 write`) — FND-180304
- `p521/src/test_verify.c:69-84` (`Wycheproof one-shot public SHA-512 calls`) — FND-180304
- `p521/src/sha512.h:33-36` (`p521_hmac_sha512_* declarations`) — FND-122111
- `p521/src/sha512_impl.h:141-182` (`p521_hmac_sha512_initialize, write, finalize, clear`) — FND-122111
- `p521/src/tests.c:1-40` (`tests.c includes and test harness`) — FND-122111
- `p521/src/test_verify.c:693-719` (`test_recovery_and_callbacks RFC 6979 section`) — FND-122111
- `p521/src/sha512.h:1-50` (`sha512.h`) — FND-114944
- `p521/src/shake256.h:1-50` (`shake256.h`) — FND-114944
- `p521/src/sha512_impl.h:216-242` (`sha512_impl.h`) — FND-114944
- `p521/src/p521_impl.h:479` (`p521_impl.h`) — FND-114944

## Suggested fix for FND-180304

Add known-answer and split-write tests for lengths 0, 66, 111, 112, 127, 128, 129, 240 and 256 or more, splitting at unaligned offsets with starting remainders 63, 64, 65, 127, comparing one-shot against chunked results and checking the final length field.

## Suggested fix for FND-122111

Add direct unit tests in `p521/src/tests.c` checking RFC 4231 HMAC-SHA-512 Test Cases 1 through 7, covering short keys, 128-byte keys, 131-byte keys (`size > 128`), and chunked writes.

## Suggested fix for FND-114944

Re-audit the SHA-512 deterministic nonce implementation and add direct known-answer tests covering the internal key, value, multi-chunk output, and retry transitions.
