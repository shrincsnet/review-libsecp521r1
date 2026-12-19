# Reproduction — Stop failed pubkey and label serialization from producing a valid P-521 point encoding

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/p521_impl.h`

## Cited source locations

- `p521/src/p521_impl.h:262-272` (`secp521r1_pubkey_load`) — FND-106209
- `p521/src/p521_impl.h:292-326` (`secp521r1_ec_pubkey_serialize`) — FND-106209
- `p521/src/p521_impl.h:329-362` (`secp521r1_ec_pubkey_cmp, p521_pubkey_sort_cmp, secp521r1_ec_pubkey_sort`) — FND-106209
- `p521/src/eckey_impl.h:23-53` (`p521_eckey_pubkey_parse_packed, p521_eckey_pubkey_serialize_packed`) — FND-106209
- `p521/src/test_verify.c:597-615` (`zero66`) — FND-106209
- `p521/src/curves/secp521r1.h:39-40` (`P521_B_LIMBS`) — FND-106209
- `p521/src/p521_impl.h:292-326` (`secp521r1_ec_pubkey_serialize`) — FND-106430
- `p521/include/secp521r1.h:177-183` (`secp521r1_ec_pubkey_serialize declaration`) — FND-106430
- `p521/src/modules/silentpayments/main_impl.h:310-339` (`secp521r1_silentpayments_recipient_label_parse and label_serialize`) — FND-106430
- `p521/include/secp521r1_silentpayments.h:113-124` (`secp521r1_silentpayments_recipient_label_serialize declaration`) — FND-106430
- `p521/src/group_impl.h:891-903` (`p521_ge_to_bytes_ext (0x40 disjoint sentinel contrast)`) — FND-106430
- `p521/README.md:22-37` (`packed66 x = 0 valid finite point specification`) — FND-106430
- `p521/src/test_verify.c:753-778` (`counting_illegal_cb returning illegal_callback tests`) — FND-106430

## Suggested fix for FND-106209

Track validity flags for both keys in `secp521r1_ec_pubkey_cmp` and compare them before `memcmp`, or fill failed buffers with an impossible leading byte such as `0x02` or `0xff`.

## Suggested fix for FND-106430

Add `SECP521R1_WARN_UNUSED_RESULT` to both `secp521r1_ec_pubkey_serialize` and `secp521r1_silentpayments_recipient_label_serialize` (matching `secp521r1_hd_xpub_serialize`), and on `SECP521R1_EC_PACKED` failure write a disjoint unparseable sentinel byte such as `0x40` in byte 0 (matching `p521/src/group_impl.h`, lines 891-903) rather than `0x00^66`.
