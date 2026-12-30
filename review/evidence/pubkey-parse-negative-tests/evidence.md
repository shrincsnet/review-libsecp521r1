# Recorded evidence — Add negative and encoding tests for public key parsing

Question: Should the deterministic tests cover spare bits, x = p, invalid prefixes, cross-length aliases and the 0x04 serializer prefix in secp521r1_ec_pubkey_parse?

## FND-132734 — No packed66 test rejects x = p, leaving p521_eckey_pubkey_parse_packed range check unguarded

- Severity: **informational** · Reviews: 3
- Full record: [FND-132734](https://shrincs.review/findings/FND-132734/)

In rbitcoin-org/libsecp521r1, unit tests assert rejection of the six packed66 reserved bits (0x7e), but no vector, unit test, fuzz run, or Python self-test passes x = p (0x01||0xff^65 or 0x81||0xff^65) to packed66 parsing; mutating L35 to set_bytes_mod + normalize_var passes all suites.

### What is happening

This finding is about `libsecp521r1`, not SHRINCS itself. Unit tests in `p521/src/test_verify.c` (lines 853-862) assert rejection of all six reserved bits `6..1`, but no test anywhere in the repository passes `x = p` (`0x01` or `0x81` followed by 65 `0xff` bytes) to `p521_eckey_pubkey_parse_packed` or `secp521r1_ec_pubkey_parse`. The vendored `roasbeef_packed66` vectors are strictly positive, `p521/src/tests.c` never invokes packed66 parsing, and the exhaustive, fuzz, and Python checks never test `x = p` on packed66 input.

### Why it matters

Line 35 is intact today. Because lines 29-33 restrict `xbuf` to `[0, p]`, `x = p` is the only input reaching line 36. Replacing lines 35-37 with `p521_fe_set_bytes_mod` followed by `p521_fe_normalize_var` passes every shipped suite while folding `x = p` to `0 mod p` and decoding non-canonical inputs into `(0, +/-sqrt(b))`.

## FND-176954 — Packed66 negative tests assert six single-bit prefixes from bases 0x01 and 0x81 only

- Severity: **informational** · Reviews: 3
- Full record: [FND-176954](https://shrincs.review/findings/FND-176954/)

Only 12 of the 252 invalid packed66 first bytes are asserted to fail parse: test_verify.c L857-862 mutates one bit on a 0x01-base key (0x03..0x41), test_link.c L117-124 the same on a 0x81-base key (0x83..0xc1). Bases 0x00/0x80 and multi-bit prefixes (0x7e, 0xfe) are untested; no fuzz corpus.

### What is happening

The tests assert rejection of only 12 of those 252 bytes, all single-bit changes. `p521/src/test_verify.c` lines 857-862 start from a key serialized with prefix `0x01` and set one reserved bit, producing `0x03`, `0x05`, `0x09`, `0x11`, `0x21`, `0x41`. `p521/src/test_link.c` lines 117-124 do the same on a key whose prefix is `0x81`, producing `0x83`, `0x85`, `0x89`, `0x91`, `0xa1`, `0xc1`. No test uses a `0x00` or `0x80` base, no row sets two or more reserved bits (`0x7e`, `0xfe`), and no fuzz corpus is committed.

### Why it matters

Today the single mask at line 29 rejects all 252 bytes, so no value is wrong. The gap is regression depth: a mask narrowed for one parity or one x-top-bit value would pass every deterministic prefix row. The standalone fuzz runner generates no 66-byte selector-0 input, so its canonical round-trip check never sees this case.

## FND-237715 — libsecp521r1 tests omit cross-length prefix aliases and 132/134-byte lengths in ec_pubkey_parse

- Severity: **informational** · Reviews: 3
- Full record: [FND-237715](https://shrincs.review/findings/FND-237715/)

In rbitcoin-org/libsecp521r1, secp521r1_ec_pubkey_parse dispatches on exact length (66, 67, 133), but deterministic tests and vectors never test 67/133-byte packed66 prefixes, 66-byte 0x02/0x04/0x06/0x07, 67-byte 0x04/0x06/0x07, 133-byte 0x02/0x03, or 132/134-byte lengths.

### What is happening

This finding is about a test-coverage gap in `rbitcoin-org/libsecp521r1`, not the SHRINCS scheme itself. Across all deterministic tests and vector files, `secp521r1_ec_pubkey_parse` is never tested with cross-length prefix aliases or 132/134-byte SEC1 lengths. Specifically, no test passes 66-byte inputs starting with `0x02`, `0x04`, `0x06`, or `0x07`, 67-byte inputs starting with packed66 prefixes (`0x00`, `0x01`, `0x80`, `0x81`) or `0x04`/`0x06`/`0x07`, 133-byte inputs starting with packed66 prefixes or `0x02`/`0x03`, or truncated/extended 132-byte and 134-byte SEC1 buffers. Even the 65-byte and 68-byte checks in `p521/src/test_verify.c` lines 874-875 pass a buffer whose first byte was overwritten to `0x05`.

### Why it matters

Yes for regression coverage of consensus point parsing. If a future refactor changes exact length equality checks into range checks or introduces prefix-first dispatch, all deterministic tests and vectors would still pass.

## FND-125609 — No test checks the 0x04 prefix of the 133-byte key encoding; a serializer emitting 0x06 or 0x07 passes

- Severity: **informational** · Reviews: 2
- Full record: [FND-125609](https://shrincs.review/findings/FND-125609/)

libsecp521r1's header says the 133-byte form is 0x04 || x || y. The tests serialize it at three places and only parse it back, and the parser also accepts 0x06 and 0x07. With the serializer changed to emit the hybrid prefix, check-tests, check-exhaustive-orders, check-fuzz and check-ctime all pass.

### What is happening

This is about the tests of the P-521 library libsecp521r1, not about SHRINCS. The tests produce the 133-byte form at three places. Each time they only parse the bytes back and compare keys, or overwrite the first byte before using it. Because the parser accepts hybrid first bytes, a serializer that writes `0x06` or `0x07` instead of `0x04` passes every test target. I made that one-line change and ran all four targets: all pass.

### Why it matters

As a gap in testing. The first byte is the part of this encoding that other software checks first, and a strict SEC1 reader refuses hybrid keys. A regression there would be seen by the other party and not by this suite. The pinned serializer does write `0x04`: it is the only first byte in my own calls on five points and six keys.

## FND-119912 — fuzz_p521.c has no seed corpus and standalone case 0 never reaches 67-byte or 133-byte SEC1 parsing

- Severity: **informational** · Reviews: 2
- Full record: [FND-119912](https://shrincs.review/findings/FND-119912/)

In rbitcoin-org/libsecp521r1, fuzz_p521.c ships no seed corpus for libFuzzer, its 4000-input standalone runner reaches 67B/133B SEC1 header parsing 0 times in case 0, and no deterministic test passes non-zero spare bits (b[1] & 0xfe) or (b[67] & 0xfe) to secp521r1_ec_pubkey_parse.

### What is happening

This finding is about a fuzzing and test-vector coverage gap in `rbitcoin-org/libsecp521r1`. The repository ships no fuzzer seed corpus for `fuzz_p521.c`, and exact replay of the 4,000-input standalone runner shows that zero of its 500 `case 0` inputs reach 67-byte (`0x02`/`0x03`) or 133-byte (`0x04`/`0x06`/`0x07`) SEC1 parsing, so spare-bit rejection (`(b[1] & 0xfe) != 0` or `(b[67] & 0xfe) != 0`) is never exercised there. Across the deterministic `secp521r1_ec_pubkey_parse` tests, spare-bit rejection is tested only on 66-byte packed inputs, never on 67-byte or 133-byte SEC1 inputs.

### Why it matters

Yes for parser regression coverage. Although `p521_fe_set_bytes_limit` currently rejects top spare bits (and `p521/src/tests.c` tests it directly), a regression in `p521_eckey_pubkey_parse` that masks or truncates the leading byte of 67-byte or 133-byte SEC1 coordinates would not be caught by `check-fuzz`, `test_verify`, or `test_link`.
