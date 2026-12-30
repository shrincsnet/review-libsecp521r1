# Reproduction — Add missing adaptor, MuSig2 adaptor and aux_rand tests

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `bip-p521-schnorr.md:13-16` — FND-323948
- `bip-p521-schnorr.md:40` — FND-323948
- `bip-p521-schnorr.md:124-131` — FND-323948
- `src/secp521r1/p521/include/secp521r1_musig.h:12-14` — FND-323948
- `src/secp521r1/p521/include/secp521r1_musig.h:152-156` — FND-323948
- `src/secp521r1/p521/include/secp521r1_musig.h:179-180` — FND-323948
- `src/secp521r1/p521/src/test_verify.c:549-550` — FND-323948
- `src/secp521r1/p521/src/test_verify.c:626-632` — FND-323948
- `src/secp521r1/p521/src/test_verify.c:692` — FND-323948
- `src/secp521r1/p521/src/test_verify.c:766-800` — FND-323948
- `src/secp521r1/p521/include/secp521r1_schnorrsig.h:38-72` — FND-323948
- `p521/src/test_verify.c:424-459` — FND-323948
- `p521/tools/reference.py:264-282` — FND-323948
- `p521/tools/reference.py:425-489` — FND-323948
- `p521/vectors/roasbeef_packed66/adaptor.txt:1-9` — FND-323948
- `p521/include/secp521r1_schnorrsig.h:65-73` (`secp521r1_adaptor_extract public contract permitting adaptor_point == NULL`) — FND-172237
- `p521/src/modules/schnorrsig/main_impl.h:276-338` (`secp521r1_adaptor_extract implementation (NULL adaptor_point, !r_eq, ov1/ov2, t == 0, memczero)`) — FND-172237
- `p521/src/test_verify.c:254-274` (`test_verify.c Roasbeef adaptor_extract calls (L257, L272: valid non-NULL adaptor_point only)`) — FND-172237
- `p521/src/test_verify.c:454-460` (`test_verify.c MuSig2 adaptor_extract call (L457: valid non-NULL adaptor_point only)`) — FND-172237
- `p521/src/test_verify.c:1051-1075` (`test_negative_and_boundary_apis covers adaptor_adapt negative cases but omits adaptor_extract`) — FND-172237
- `p521/src/ctime_tests.c:252-268` (`ctime_tests.c adaptor_extract calls (L256 valid &pk2; L262 mismatched &pk without checking zeroed ex`) — FND-172237
- `p521/src/tests_exhaustive_order_impl.h:358-365` (`tests_exhaustive_order_impl.h adaptor_extract call (L361: valid non-NULL &pkt only)`) — FND-172237
- `p521/fuzz/fuzz_p521.c:123-134` (`fuzz_p521.c case 2 exercises schnorrsig_verify and adaptor_preverify only, omitting adaptor_extract`) — FND-172237
- `p521/include/secp521r1_schnorrsig.h:47-55` (`secp521r1_adaptor_preverify public declaration`) — FND-174445
- `p521/src/modules/schnorrsig/main_impl.h:211-249` (`secp521r1_adaptor_preverify implementation (six untested reachable rejection paths)`) — FND-174445
- `p521/src/test_verify.c:240-274` (`test_verify.c Roasbeef Schnorr/adaptor checks (L253, L268 positive-only adaptor_preverify vs L242-24`) — FND-174445
- `p521/src/test_verify.c:452-460` (`test_verify.c MuSig2 adaptor_preverify call (L454 positive-only)`) — FND-174445
- `p521/src/tests_exhaustive_order_impl.h:348-365` (`tests_exhaustive_order_impl.h adaptor_preverify call (L358 positive-only)`) — FND-174445
- `p521/fuzz/fuzz_p521.c:123-134` (`fuzz_p521.c case 2 adaptor_preverify call (L129-130 checks only 0 || 1 with &pk, &pk)`) — FND-174445
- `p521/tools/reference.py:474-487` (`reference.py adaptor.txt check (L481 positive-only adaptor_preverify)`) — FND-174445
- `p521/src/modules/schnorrsig/main_impl.h:251-274` (`secp521r1_adaptor_adapt (direct answer to LEAD-auto-FND-120052-2)`) — FND-174445
- `p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed (constant-time analysis for LEAD-auto-FND-120052-2)`) — FND-174445
- `p521/include/secp521r1_schnorrsig.h:16-25` (`secp521r1_schnorrsig_sign documentation and declaration`) — FND-165093
- `p521/src/modules/schnorrsig/main_impl.h:12-26` (`p521_schnorr_mask_secret frames all 32 aux_rand32 bytes`) — FND-165093
- `p521/src/test_verify.c:238-243` (`Schnorr sign KAT with aux32 = 0^31 || 0x04 and byte compare`) — FND-165093
- `p521/src/test_verify.c:246-267` (`adaptor_presign even and odd KATs with aux32 = 0^31 || 0x04`) — FND-165093
- `p521/src/ctime_tests.c:159-162` (`ctime aux32 non-zero full-pattern fill`) — FND-165093
- `p521/src/ctime_tests.c:228-245` (`ctime schnorrsig_sign and adaptor_presign checks return and verify only`) — FND-165093
- `p521/src/tests_exhaustive_order_impl.h:203-209` (`exhaustive Schnorr sign with full-pattern aux32, verify only`) — FND-165093
- `p521/src/tests_exhaustive_order_impl.h:353-363` (`exhaustive adaptor_presign with full-pattern aux32, verify and extract only`) — FND-165093
- `p521/tools/reference.py:420-423` (`reference.py only schnorr_sign KAT call uses 0^31 || 0x04`) — FND-165093
- `p521/tools/reference.py:474-485` (`reference.py only adaptor_presign KAT call uses 0^31 || 0x04`) — FND-165093

## Suggested fix for FND-323948

Add a MuSig2-with-adaptor round trip in test_verify.c with the same inputs and adaptor secret 3, making the effective nonce odd, checking partial-signature and pre-signature verification, adaptation, final verification and extraction.

## Suggested fix for FND-172237

Add `secp521r1_adaptor_extract` tests in `test_verify.c` covering `adaptor_point == NULL` (including `secp521r1_context_static`), mismatched `R`, `s/z >= n`, `s == z`, invalid `adaptor_point`, and sentinel-checked failure zeroing (including `ctime_tests.c:267`).

## Suggested fix for FND-174445

Add `== 0` tests in `p521/src/test_verify.c` (including `secp521r1_context_static`) covering: (1) flipped `z`/`R`, wrong message, wrong key, or wrong adaptor point; (2) malformed packed `R` (`0x7e` bits, `x == p`, off-curve `x`); (3) `z >= n` (including `z_valid + n`); (4) invalid/zeroed keys; (5) `R == T`; and (6) null-pointer `ARG_CHECK` guards via `counting_illegal_cb`.

## Suggested fix for FND-165093

Add a known-answer vector for `secp521r1_schnorrsig_sign` and one for `secp521r1_adaptor_presign` whose `aux_rand32` has non-zero bytes at positions 0 to 30 (for example `0x00..0x1f`, or the ctime test's `i*13+29` pattern), and assert the exact 132-byte signature or presignature.
