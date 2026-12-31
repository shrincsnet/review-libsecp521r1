# Recorded evidence — Document the SHAKE256 framing source in UPSTREAM.md

Question: Should p521/UPSTREAM.md note that the SHA-512 and SHAKE256 rows share structure with the SHA-256 files but take the SHAKE256 output-length framing and master example from libp521/v4?

## FND-164250 — P-521 UPSTREAM.md leaves the source of SHAKE256 framing out of the SHA-512 and SHAKE256 rows

- Severity: **informational** · Reviews: 3
- Full record: [FND-164250](https://shrincs.review/findings/FND-164250/)

UPSTREAM.md points both P-521 hashes to SHA-256 files. The SHA-512 HMAC layout has a counterpart there. The rule that feeds the output length into SHAKE256 comes from libp521/v4. A rebase check using those two files misses this part of the master test vector.

### What is happening

This concerns the P-521 library documentation outside SHRINCS itself. The table leaves the extent of the adaptation unclear. The SHA-512 HMAC code follows the structure of the cited SHA-256 code. For SHAKE256, the rule for writing the output length into the input comes from libp521/v4. Neither listed counterpart contains that rule.

### Why it matters

A maintainer could select the wrong reference when checking a port. Requesting 130 bytes of SHAKE256 output is only half the job for the master key. The code also writes 130 into the input before the seed. Omitting that write changes the chain code even with both listed files unchanged.
