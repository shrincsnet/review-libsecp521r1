# Recorded evidence — Fix adaptor_extract aliasing and validate packed R in adapt/extract

Question: Should secp521r1_adaptor_extract read and validate sig132/presig132 before writing adaptor_secret66, and should adaptor_adapt and adaptor_extract parse the packed R before using it?

## FND-108449 — secp521r1_adaptor_extract pre-zeroes aliased sig132/presig132 before parsing s, z and fails open with return 1

- Severity: **low** · Reviews: 1
- Full record: [FND-108449](https://shrincs.review/findings/FND-108449/)

In rbitcoin-org/libsecp521r1, secp521r1_adaptor_extract zeroes adaptor_secret66 at line 286 before reading sig132 and presig132. Aliasing adaptor_secret66 with sig132+66 or presig132+66 under adaptor_point==NULL bypasses s>=n/z>=n checks and fails open returning 1 with -z or s.

### What is happening

`secp521r1_adaptor_extract` (`main_impl.h` line 286) executes `memset(adaptor_secret66, 0, 66)` before reading `sig132` and `presig132` (lines 298, 305–306), despite already clearing on failure at line 331. When `adaptor_secret66` aliases `sig132 + 66` or `presig132 + 66`:

- With `adaptor_point == NULL`, line 286 wipes `s` or `z` to `0` before lines 305–306, bypassing `s >= n` / `z >= n` overflow checks and failing open (`return 1`) with wrong secret `-z mod n` or `s`.
- With `adaptor_point != NULL`, line 286 destroys the input scalar in place and falsely rejects valid extractions (`return 0`).

### Why it matters

Yes, at **low** severity. Disjoint callers are unaffected, so core unforgeability holds; however, legal C89 same-type buffer reuse fails open with a wrong secret and bypassed scalar range checks.

## FND-112572 — secp521r1_adaptor_extract zeroes output before reading inputs, returning wrong secret on alias

- Severity: **low** · Reviews: 2
- Full record: [FND-112572](https://shrincs.review/findings/FND-112572/)

secp521r1_adaptor_extract executes memset(adaptor_secret66, 0, 66) at line 286 before reading sig132 and presig132. When adaptor_point is NULL and adaptor_secret66 aliases sig132+66 (z != 0) or presig132+66 (s != 0), it silently writes n - z or s and returns 1 instead of (s - z) mod n.

### What is happening

This finding concerns rbitcoin-org/libsecp521r1, not SHRINCS itself. In p521/src/modules/schnorrsig/main_impl.h (lines 276-338), secp521r1_adaptor_extract runs memset(adaptor_secret66, 0, 66) at line 286 before reading sig132 or presig132 at lines 298, 305, and 306. When adaptor_point is NULL and adaptor_secret66 aliases sig132 + 66 (with z != 0), s becomes zero while R matches, so it silently writes n - z and returns 1. Aliasing presig132 + 66 (with s != 0) silently writes s and returns 1. Overlapping R bytes 0..65 or passing non-NULL adaptor_point destroys the input bytes and returns 0.

### Why it matters

A caller reusing either scalar buffer with adaptor_point NULL gets a success return with a corrupted secret instead of (s - z) mod n, contradicting the header and diverging from secp521r1_adaptor_adapt. No test covers adaptor_point NULL or aliasing.

## FND-110398 — secp521r1_adaptor_adapt and adaptor_extract accept non-canonical packed66 R without parsing

- Severity: **low** · Reviews: 3
- Full record: [FND-110398](https://shrincs.review/findings/FND-110398/)

At rbitcoin-org/libsecp521r1 5576d1d, adaptor_adapt copies presig132[0..65] to sig132 and adaptor_extract compares it without packed66 parsing; malformed R (reserved 0x7e bits or off-curve x) returns success where preverify, verify and the libp521 reference reject.

### What is happening

Neither function parses R as packed66. `secp521r1_schnorrsig_verify` (lines 109-111) and `secp521r1_adaptor_preverify` (lines 224-226) call `p521_eckey_pubkey_parse_packed` (`p521/src/eckey_impl.h` lines 23-39), which rejects reserved 0x7e bits, x >= p, and off-curve x. The libp521 reference requires `ValidPacked(pre[:66])` in Adapt and Extract (`internal/curve/adaptor.go` lines 79-108; `encoding.go` lines 40-44), so the C port accepts malformed R that the reference and its own verifiers reject.

### Why it matters

For R = `0x7e || 0x00^65`, adapt and extract return 1, yielding an unparseable signature or extracting t for an encoding the verifiers reject. No forgery follows because verification rejects the R bytes; this is a low-severity input-validation and reference-consistency defect.
