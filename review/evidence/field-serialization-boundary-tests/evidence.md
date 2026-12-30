# Recorded evidence — Add field byte-parsing boundary tests and stop stale buffers hiding zero-output failures

Question: Should run_field_tests cover the 2^512 byte seam, every single high bit rejected by p521_fe_set_bytes_limit, and pre-filled output buffers for the zero-vector checks?

## FND-121568 — No test vector covers the 2^512 - 1 / 2^512 boundary across bytes 1..2

- Severity: **informational** · Reviews: 2
- Full record: [FND-121568](https://shrincs.review/findings/FND-121568/)

p521_fe_vecs[5].b (secp521r1.h:15) encodes 2^520 - 1 (0x00||0xff^65), not 2^512 - 1 (0x00,0x00,0xff^64). Across all 16 p521_fe_vecs rows and all deterministic tests in tests.c:101-134, no vector exercises 2^512 - 1 or 2^512 at the byte[1..2] (w[7]/w[8]) serialization seam.

### What is happening

This is a test-vector gap in `libsecp521r1`. Line 15 (`p521_fe_vecs[5].b`) encodes `2^520 - 1` (`0x00 || 0xff^65`, which tests the `byte[1]`-to-`byte[0]` boundary at bit 520), not `2^512 - 1` (`0x00, 0x00, 0xff^64`). Neither any of the 16 entries in `p521_fe_vecs` nor any deterministic boundary check in `p521/src/tests.c` (lines 101-134) tests `2^512 - 1` or `2^512` across the `byte[1..2]` seam.

### Why it matters

Static inspection confirms `p521_bytes_to_words` and `p521_fe_impl_get_bytes` currently align `byte[1]` and `byte[2]` properly, so there is no runtime flaw today. However, without deterministic `2^512 - 1` and `2^512` round-trip and addition-by-1 vectors, a subtle off-by-one shift or byte-offset regression at the 64-byte/2-byte boundary could slip past fixed vector tests.

## FND-256746 — libsecp521r1 tests omit bit 527 and bits 522 to 526 in p521_fe_set_bytes_limit

- Severity: **informational** · Reviews: 4
- Full record: [FND-256746](https://shrincs.review/findings/FND-256746/)

Both libsecp521r1 field backends reject top bits 521 to 527 in p521_fe_set_bytes_limit, matching the node parser, but every rejecting high-bit test sets bit 521 (0x02 or 0xff); no test isolates bit 527 (0x80) or bits 522 to 526, so a 0x02 or 0x7e mask passes.

### What is happening

This finding is about the libsecp521r1 P-521 field test suite, not SHRINCS itself. Both field backends accept 0 to p minus 1 today, matching src/crypto/p521.cpp (lines 318-332). However, across all unit, constant-time, verification, exhaustive, and fuzz tests in libsecp521r1, no test passes p521_fe_set_bytes_limit an encoding with only bit 527 set (0x80) or bits 522 to 526 set without bit 521; every rejecting high-bit test sets bit 521.

### Why it matters

Yes for canonical field-parsing regression coverage. If either backend's overflow check were narrowed to bit 521 alone, or copied the packed66 0x7e mask that ignores bit 527, every shipped test in libsecp521r1 would still pass while non-canonical bit-527 encodings silently aliased to canonical field elements.

## FND-121139 — run_field_tests does not pre-fill buf before p521_fe_vecs[0] zero-output checks

- Severity: **informational** · Reviews: 3
- Full record: [FND-121139](https://shrincs.review/findings/FND-121139/)

In p521/src/tests.c:47-92, buf[66] is uninitialized before p521_fe_vecs[0].a (all-zero) and is never refilled with non-zero bytes before v->sqr (L83) or v->inv (L90), both of which expect 0x00^66 right after v->mul (L78) already zeroed buf, so sqr and inv compare zeros against stale zeros.

### What is happening

This is a test-assertion weakness in `libsecp521r1`. `run_field_tests` never pre-fills `buf` (or the working field element `c`) with non-zero sentinel bytes before testing `p521_fe_vecs[0]`. Before `v->a` (line 56), `buf` is uninitialized stack memory. Worse, after `v->mul` writes 66 zero bytes into `buf` (line 78) and zeroes `c` (line 77), neither `buf` nor `c` is dirtied before `v->sqr` (lines 82-84) or `v->inv` (lines 87-91), so both check zeros on top of already-zeroed memory.

### Why it matters

The production field functions currently write all output limbs and all 66 bytes on zero inputs, so there is no runtime flaw today. However, on `p521_fe_vecs[0]`, a regression where `p521_fe_sqr`, `p521_fe_inv`, or `p521_fe_get_bytes` returned early without overwriting `c` or `buf` on zero input would still pass lines 84 and 91 against stale zeros.
