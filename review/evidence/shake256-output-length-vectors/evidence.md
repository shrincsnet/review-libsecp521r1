# Recorded evidence — Add SHAKE256 known-answer vectors for 16, 32 and 64-byte outputs

Question: Should shake256.txt pin the output-length framing at 16, 32 and 64 bytes as well as 66 and 130?

## FND-387660 — shake256.txt vectors pin out_len domain separation only at 66 and 130 bytes, omitting 16, 32, and 64

- Severity: **informational** · Reviews: 2
- Full record: [FND-387660](https://shrincs.review/findings/FND-387660/)

At rbitcoin-org/libsecp521r1 5576d1da (PIN-EXT-ext-libsecp521r1), p521/vectors/roasbeef_packed66/shake256.txt has 12 rows covering only 66-, 130-, and 132-byte outputs. No row pins the 8-byte out_len frame (shake256_impl.h L139-140) at 16-, 32-, or 64-byte output lengths.

### What is happening

Enumerating all 12 rows of `shake256.txt` shows only three byte sizes: 130 bytes (3 rows), 66 bytes (5 rows), and 132 bytes (4 rows of two 66-byte values). No committed row pins 16-, 32-, or 64-byte outputs, even though the library uses those output lengths.

### Why it matters

Because `out_len` is domain-separated into the hash state, a mismatch between the declared and squeezed length at a 16-, 32-, or 64-byte call site would pass self-consistent round-trips while diverging from other implementations.
