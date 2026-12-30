# Recorded evidence — Add vectors for compressed SEC1 export and HD key IDs on edge-case packed keys

Question: Should the tests check compressed SEC1 export and HD key IDs against independent expected bytes for packed keys where the y-parity bit and top x bit differ?

## FND-155192 — No test checks the SEC1 compressed export of the four packed P-521 keys with 65 trailing zero bytes

- Severity: **informational** · Reviews: 2
- Full record: [FND-155192](https://shrincs.review/findings/FND-155192/)

The only SEC1 compressed export calls in the shipped tests and fuzz harness round-trip one key through the library's own parser; no test asserts the 0x02/0x03 prefix or the first x byte against an independent value, and the four packed keys with 65 trailing zero bytes are never exported.

### What is happening

No shipped test checks those SEC1 bytes. The two compressed export calls, in p521/src/test_link.c lines 128-131 and p521/fuzz/fuzz_p521.c lines 81-83, parse the result back with the same library and compare points. No test asserts the prefix or the first x byte against an outside value, and none exports the four valid packed keys with 65 trailing zero bytes: x = 0 or x = 2^520, each at even and odd y.

### Why it matters

Weakly. A port that swapped 0x02 and 0x03 in both directions, or misread bit 0 when copying the packed x into the SEC1 field, still passes every round-trip check. The boundary keys give expected bytes: 0x02 or 0x03, then 66 zeros for x = 0, or 0x01 and 65 zeros for x = 2^520, chosen by parity.

## FND-155777 — P-521 HD key-ID vectors never separate y parity from the top x bit

- Severity: **informational** · Reviews: 3
- Full record: [FND-155777](https://shrincs.review/findings/FND-155777/)

All three shipped HD key-ID vectors have packed66 byte 0 in {0x00, 0x81}, where bit 7 equals bit 0, and the C test compares only the master and hardened IDs. No fixture computes an ID for the generator rows k=1 and k=n-1 (0x00 and 0x80) or compares the packed66 and compressed SEC1 import routes.

### What is happening

In `rbitcoin-org/libsecp521r1` the shipped key-identifier vectors all lie in one parity class: master `0x81`, hardened child `0x00`, normal child `0x81`, where bit 7 equals bit 0. The C test compares identifiers only for the master and hardened child; the normal-child identifier vector is never compared. No test computes an identifier for the generator rows k=1 and k=n-1 in `p521_ge_vecs`, whose packed first bytes are `0x00` and `0x80`, and none compares an identifier after a compressed SEC1 import with the packed66 route.

### Why it matters

Yes, as a test-coverage gap. Because every checked vector has bit 7 equal to bit 0, an implementation setting bit 7 from the top x bit instead of the parity of y would still reproduce both expected identifiers and pass the suite. It would serialize G and its negative, the k=n-1 row, to the same 66 bytes and give them the same identifier and fingerprint. The current code uses the parity of y and distinguishes them.
