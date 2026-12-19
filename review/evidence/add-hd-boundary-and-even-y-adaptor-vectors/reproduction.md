# Reproduction — Add HD boundary-index and even-y adaptor test vectors

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/vectors/roasbeef_packed66/hd.txt:7-13` (`hd/hardened.input and hd/normal.input child indices`) — FND-112756
- `p521/src/test_verify.c:166-221` (`test_roasbeef_vectors HD child indices`) — FND-112756
- `p521/src/ctime_tests.c:287-307` (`run_api_ctime_tests HD section`) — FND-112756
- `p521/tools/reference.py:408-418` (`shake256.txt HD cross-check`) — FND-112756
- `p521/src/modules/hd/main_impl.h:139-255` (`secp521r1_hd_derive_priv and secp521r1_hd_derive_pub`) — FND-112756
- `p521/src/test_verify.c:245-273` (`test_roasbeef_vectors (adaptor even/odd blocks)`) — FND-116443
- `p521/src/testdata/roasbeef_vectors.h:310-363` (`p521_rv_adaptor_even_adaptor, p521_rv_adaptor_odd_adaptor, presignatures`) — FND-116443
- `p521/vectors/roasbeef_packed66/adaptor.txt:1-9` (`even.adaptor, even.presignature, odd.adaptor, odd.presignature`) — FND-116443
- `p521/src/eckey_impl.h:23-53` (`p521_eckey_pubkey_parse_packed, p521_eckey_pubkey_serialize_packed`) — FND-116443
- `p521/src/modules/schnorrsig/main_impl.h:142-249` (`secp521r1_adaptor_presign, secp521r1_adaptor_preverify`) — FND-116443

## Suggested fix for FND-112756

Add vector rows and test calls for normal indices `0x00000000` and `0x7fffffff` and hardened indices `0x80000000` and `0xffffffff`, for both `secp521r1_hd_derive_priv` and the normal-only `secp521r1_hd_derive_pub`, with expected outputs checked against the independent reference.

## Suggested fix for FND-116443

Correct the audit record to note that `5G` and `7G` both have odd `y`, that `even`/`odd` names refer to `R`'s parity, and that covering even-`y` `T_pt` requires a separate vector (such as `1*G` or `-5*G`).
