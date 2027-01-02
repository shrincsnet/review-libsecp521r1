# Reproduction — Add Silent Payments tests for zero-match scans, multiple scan keys and zero-sum sender keys

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/silentpayments/main_impl.h:90-110` (`p521_sp_create_output_tweak (rejects t_k == 0)`) — FND-388594
- `p521/src/modules/silentpayments/main_impl.h:458-715` (`p521_sp_check_label_batch and secp521r1_silentpayments_recipient_scan_outputs`) — FND-388594
- `p521/include/secp521r1_silentpayments.h:199-239` (`secp521r1_silentpayments_recipient_scan_outputs public contract`) — FND-388594
- `p521/src/test_verify.c:516-618` (`test_silentpayments (all eight scan_outputs call sites)`) — FND-388594
- `p521/src/ctime_tests.c:385-408` (`run_api_ctime_tests (positive sender and scan_outputs call sites)`) — FND-388594
- `p521/src/ctime_tests.c:525-533` (`run_api_ctime_tests (invalid-key scan_outputs call site)`) — FND-388594
- `p521/fuzz/fuzz_p521.c:228-257` (`fuzz_p521 case 6 (single scan_outputs call discarding return value)`) — FND-388594
- `p521/src/modules/silentpayments/main_impl.h:210-239` (`seckey and keypair sum loops, sum_is_zero test and L236-239 zero-sum rejection`) — FND-390575
- `p521/src/modules/silentpayments/main_impl.h:241-253` (`ecmult_gen with the secret sum, ge_set_gej, input hash call and scalar multiply`) — FND-390575
- `p521/src/modules/silentpayments/main_impl.h:50-66` (`p521_sp_calculate_input_hash_scalar: serialize_packed return ignored, hash scalar test`) — FND-390575
- `p521/src/eckey_impl.h:41-53` (`p521_eckey_pubkey_serialize_packed returns 0 for infinity without writing pub66`) — FND-390575
- `p521/src/test_verify.c:507-523` (`sender test setup sk_in1 0x11111, kp_in2 from 0x22222 and L522 sender call`) — FND-390575
- `p521/src/test_verify.c:585-613` (`L593 zero-seckey error path and L611 second mixed-key call`) — FND-390575
- `p521/src/ctime_tests.c:143-163` (`key initialisation: key[0] = 0, key[i] = i+1`) — FND-390575
- `p521/src/ctime_tests.c:362-402` (`constant-time sender call at L392 with one valid seckey`) — FND-390575
- `p521/src/ctime_tests.c:440-455` (`bad_keys: 0, exact n, 0xff^66`) — FND-390575
- `p521/src/ctime_tests.c:510-531` (`invalid-key loop sender call at L525`) — FND-390575
- `p521/src/tests.c:1-1` (`file-level search: zero sender_create_outputs calls in tests.c`) — FND-390575
- `p521/src/tests_exhaustive.c:1-1` (`file-level search: zero sender_create_outputs calls in tests_exhaustive.c`) — FND-390575
- `p521/src/tests_exhaustive_order_impl.h:1-1` (`file-level search: zero sender_create_outputs calls`) — FND-390575
- `p521/fuzz/fuzz_p521.c:59-283` (`fuzz selectors sel = data[0] & 7: case 6 scans and labels, no sender call`) — FND-390575

## Suggested fix for FND-388594

Add a test in `p521/src/test_verify.c` paying two distinct scan keys in one transaction (including a label), scanning with both keys and an unrelated third key with a label lookup active, and asserting exact matches plus a zero-match return of 1.

## Suggested fix for FND-390575

Add a sender test with two valid seckeys summing to zero modulo n (1 and n - 1), a cancelling seckey-plus-keypair pair and an order-swapped variant, asserting return 0, zeroed outputs and restored order.
