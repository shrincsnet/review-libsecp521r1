# Reproduction — Add negative and multi-scan-key tests for Silent Payments

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/silentpayments/main_impl.h:326-339` (`secp521r1_silentpayments_recipient_label_serialize`) — FND-156028
- `p521/src/modules/silentpayments/main_impl.h:379-406` (`secp521r1_silentpayments_recipient_create_labeled_spend_pubkey`) — FND-156028
- `p521/src/test_verify.c:509-514` (`only positive label_serialize and create_labeled_spend_pubkey calls`) — FND-156028
- `p521/fuzz/fuzz_p521.c:230-237` (`label_serialize fuzz round-trip`) — FND-156028
- `p521/src/modules/silentpayments/main_impl.h:255-285` — FND-328779
- `p521/src/modules/silentpayments/main_impl.h:28-47` — FND-328779
- `p521/src/test_verify.c:495-560` — FND-328779
- `p521/src/test_verify.c:580-620` — FND-328779
- `p521/src/ctime_tests.c:385-395` — FND-328779
- `p521/fuzz/fuzz_p521.c:59-282` — FND-328779

## Suggested fix for FND-156028

Add negative test assertions in `p521/src/test_verify.c` for bad magic in `label_serialize` and for both bad label/pubkey and `B_spend + (-label) == O` in `create_labeled_spend_pubkey`.

## Suggested fix for FND-328779

Add a test with at least three recipients over two distinct scan keys, in an interleaved input order, that scans with each scan key and checks that every output is found with the expected k; optionally add the sender to the fuzz harness with a selector that builds recipients from fuzz input.
