# Reproduction — Add Silent Payments tests for the 2323-recipient limit and scan output ordering

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/include/secp521r1_silentpayments.h:36-38` (`SECP521R1_SILENTPAYMENTS_RECIPIENT_GROUP_LIMIT`) — FND-163853
- `p521/include/secp521r1_silentpayments.h:55-88` (`sender_create_outputs documentation and declaration`) — FND-163853
- `p521/src/modules/silentpayments/main_impl.h:255-292` (`sender_create_outputs sorting, group loop, limit branch, and cleanup`) — FND-163853
- `p521/src/test_verify.c:510-620` (`sender_create_outputs call sites and Silent Payments tests`) — FND-163853
- `p521/src/ctime_tests.c:388-396` (`ctime sender_create_outputs call with one recipient`) — FND-163853
- `p521/src/ctime_tests.c:520-530` (`ctime sender_create_outputs bad-key call with one recipient`) — FND-163853
- `p521/include/secp521r1_silentpayments.h:199-239` (`recipient_scan_outputs documentation and declaration`) — FND-165005
- `p521/src/modules/silentpayments/main_impl.h:678-701` (`scan_outputs result write block through found_outputs[k]`) — FND-165005
- `p521/src/test_verify.c:519-546` (`two-output Silent Payments scan with tx_outputs in k order`) — FND-165005
- `p521/src/test_verify.c:548-568` (`big_fos block aliasing every found_outputs slot to fo_slot`) — FND-165005
- `p521/src/test_verify.c:605-614` (`single-output x = 0 Silent Payments scan`) — FND-165005
- `p521/src/ctime_tests.c:397-407` (`ctime Silent Payments scan with one transaction output`) — FND-165005
- `p521/src/ctime_tests.c:520-531` (`ctime bad-key Silent Payments scan with one transaction output`) — FND-165005
- `p521/fuzz/fuzz_p521.c:238-256` (`fuzz Silent Payments scan with one tx output and one slot`) — FND-165005

## Suggested fix for FND-163853

Add sender tests at and above the limit: 2323 recipients sharing a scan key should return 1, and 2324 should return 0 with every output zeroed and caller order restored. A smaller multi-group case would also exercise sorting and cleanup.

## Suggested fix for FND-165005

Add a pinned scan test with two or more distinct `found_output` objects and a transaction whose matched outputs are in the reverse of k order (for example, swap `tx_outputs[0]` and `tx_outputs[1]` in the existing two-output scan), then assert that `found_outputs[0]` and `found_outputs[1]` hold the k=0 and k=1 matches rather than the transaction-position matches.
