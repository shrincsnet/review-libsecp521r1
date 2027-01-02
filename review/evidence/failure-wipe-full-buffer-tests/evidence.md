# Recorded evidence — Test that failing adaptor, ellsq and label routines zero the whole output buffer

Question: Should the tests check that every output byte is zeroed when adaptor_extract, ellsq_create and recipient_label_create fail?

## FND-390456 — No shipped test fails if three literal-length output wipes clear only half the buffer

- Severity: **informational** · Reviews: 3
- Full record: [FND-390456](https://shrincs.review/findings/FND-390456/)

secp521r1_adaptor_extract, secp521r1_ellsq_create and secp521r1_silentpayments_recipient_label_create wipe a literal 66 or 132 bytes on failure. Their only failing test calls check the return value, not the buffer, so a half-length wipe passes every shipped test.

### What is happening

This finding is not about the SHRINCS protocol but about the P-521 library it uses. The shipped tests never inspect the cleared bytes after a failing call: each routine receives one failing call, in the constant-time harness at p521/src/ctime_tests.c lines 262, 513 and 521, and each checks only that the return value is zero. All other shipped calls succeed, where the clearing branch does not run. A change that cleared half the buffer would leave the second half in the caller's buffer and pass the suite.

### Why it matters

The two 66-byte buffers hold secret material, an adaptor secret and a label tweak. A test that checked all 66 or 132 bytes are zero after a failure would catch such an edit. The code clears the full buffer today; this is a coverage gap only.
