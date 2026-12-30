# Reproduction — Add vectors for compressed SEC1 export and HD key IDs on edge-case packed keys

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/doc/hd.md`
- `p521/src/test_verify.c`

## Cited source locations

- `p521/include/secp521r1.h:124-130` (`public key serialization flags and SEC1/packed format comments`) — FND-155192
- `p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed`) — FND-155192
- `p521/src/eckey_impl.h:82-104` (`p521_eckey_pubkey_serialize compressed branch`) — FND-155192
- `p521/src/p521_impl.h:292-326` (`secp521r1_ec_pubkey_serialize`) — FND-155192
- `p521/src/test_verify.c:678-690` (`x = 0 packed parse and ElligatorSquared test`) — FND-155192
- `p521/fuzz/fuzz_p521.c:71-91` (`fuzz pubkey parse and canonical re-serialize round trip`) — FND-155192
- `p521/include/secp521r1.h:124-130` (`packed66 and SEC1 public key format comments`) — FND-155777
- `p521/include/secp521r1_hd.h:57-62` (`secp521r1_hd_key_id declaration and key identifier rule`) — FND-155777
- `p521/doc/hd.md:18-20` (`Key identifier (hd/id) and parent fingerprint`) — FND-155777
- `p521/src/modules/hd/main_impl.h:25-45` (`p521_hd_key_id_ge and secp521r1_hd_key_id`) — FND-155777
- `p521/src/eckey_impl.h:23-39` (`p521_eckey_pubkey_parse_packed`) — FND-155777
- `p521/src/eckey_impl.h:41-53` (`p521_eckey_pubkey_serialize_packed`) — FND-155777
- `p521/src/eckey_impl.h:55-67` (`p521_eckey_pubkey_parse compressed SEC1 branch`) — FND-155777
- `p521/src/testdata/secp521r1.h:55-56` (`p521_ge_vecs declaration and k=1 generator row`) — FND-155777
- `p521/src/testdata/secp521r1.h:66` (`p521_ge_vecs k=n-1 generator row`) — FND-155777
- `p521/src/test_verify.c:186-205` (`master and hardened HD key-ID checks`) — FND-155777
- `p521/src/testdata/roasbeef_vectors.h:273-276` (`p521_rv_hd_hd_normal_id unused expected vector`) — FND-155777
- `p521/vectors/roasbeef_packed66/hd.txt:4-16` (`hd/master.id, hd/hardened.id and hd/normal.id vectors`) — FND-155777

## Suggested fix for FND-155192

Add a test that packs those four keys, serializes each as compressed SEC1, compares all 67 bytes with independently computed values, parses each back and recovers the packed key. Checking the two leading bytes plus the full round trip detects both errors.

## Suggested fix for FND-155777

Add expected 32-byte identifiers for the k=1 and k=n-1 rows, from their packed66 bytes and from a 67-byte compressed SEC1 import of each point, and compare all 32 bytes for both routes. Also compare the unused normal-child identifier.
