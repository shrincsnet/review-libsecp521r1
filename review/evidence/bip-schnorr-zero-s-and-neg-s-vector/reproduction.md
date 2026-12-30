# Reproduction — Clarify s = 0 in the P-521 Schnorr BIP and add an (r, n-s) negative vector

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_schnorrsig.h`
- `p521/src/test_verify.c`

## Cited source locations

- `bip-p521-schnorr.md:100-108` (`verification scalar range and equation`) — FND-191758
- `bip-p521-schnorr.md:153-178` (`test vector notes: k=0 note and s=0 invalid bullet`) — FND-191758
- `bip-p521-schnorr/reference.py:139-149` (`verify rejects only s >= N`) — FND-191758
- `p521/include/secp521r1_schnorrsig.h:11-34` (`public header 132-byte signature, no s range statement`) — FND-191758
- `p521/src/modules/schnorrsig/main_impl.h:261-264` (`internal comment 0 <= s < n including s == 0`) — FND-191758
- `bip-p521-schnorr.md:93-108` — FND-333997
- `bip-p521-schnorr.md:54-57` — FND-333997
- `bip-p521-schnorr/test-vectors.csv:2-24` — FND-333997
- `bip-p521-schnorr/gen_vectors.py:52-84` — FND-333997
- `bip-p521-schnorr/differential.py:29-82` — FND-333997
- `bip-p521-schnorr/reference.py:139-149` — FND-333997
- `p521/src/p521_impl.h:431-446` — FND-333997
- `p521/src/p521_impl.h:457-471` — FND-333997
- `p521/src/p521_impl.h:844-892` — FND-333997
- `p521/src/modules/schnorrsig/main_impl.h:98-125` — FND-333997
- `p521/src/test_verify.c:238-273` — FND-333997

## Suggested fix for FND-191758

Add a sentence next to `s = 0` mirroring the nonce note, or state in the verification step that zero scalar is accepted when the equation holds; optionally state `0 <= s < n` in the public header documentation.

## Suggested fix for FND-333997

Add a negative row in test-vectors.csv, generated in gen_vectors.py, keeping r fixed and replacing s with n - s, expecting FALSE.
