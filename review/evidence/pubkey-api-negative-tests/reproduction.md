# Reproduction — Add pubkey load, combine and parse boundary tests

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/p521_impl.h`
- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/p521_impl.h:259-272` (`secp521r1_pubkey_load`) — FND-388852
- `p521/src/test_verify.c:753-778` (`test_recovery_and_callbacks: zeroed public key and zeroed keypair`) — FND-388852
- `p521/src/test_verify.c:570-580` (`tampered prevouts summary, including an off-curve point`) — FND-388852
- `p521/src/modules/silentpayments/main_impl.h:566-583` (`separate range and curve checks of the prevouts summary`) — FND-388852
- `p521/src/p521_impl.h:760-785` (`secp521r1_ec_pubkey_combine argument checks and zeroing`) — FND-388147
- `p521/src/test_verify.c:840-851` (`test_negative_and_boundary_apis combine call with count 2`) — FND-388147
- `p521/src/tests_exhaustive_order_impl.h:273` (`exhaustive combine call with count 2`) — FND-388147
- `p521/src/tests_exhaustive_order_impl.h:279` (`exhaustive combine call with count 2`) — FND-388147
- `p521/src/tests.c:1-1` (`tests.c has no combine call (file-level search)`) — FND-388147
- `p521/src/p521_impl.h:760-785` (`secp521r1_ec_pubkey_combine loop and p521_gej_add_ge_var call`) — FND-391625
- `p521/src/group_impl.h:600-616` (`p521_gej_impl_add_ge_var rzr == NULL path and L610-612 doubling branch`) — FND-391625
- `p521/src/test_verify.c:840-851` (`combine(P, -P) expects failure`) — FND-391625
- `p521/src/tests_exhaustive_order_impl.h:245-281` (`exhaustive small-order combine loop including a == b`) — FND-391625
- `p521/src/tests.c:1-1` (`file-level search: zero ec_pubkey_combine calls in tests.c`) — FND-391625
- `p521/src/tests_exhaustive.c:1-1` (`file-level search: zero ec_pubkey_combine calls; includes tests_exhaustive_order_impl.h at L9`) — FND-391625
- `p521/src/ctime_tests.c:1-1` (`file-level search: zero ec_pubkey_combine calls in ctime_tests.c`) — FND-391625
- `p521/src/p521_impl.h:278-290` (`secp521r1_ec_pubkey_parse: memset output L282 before input read L284`) — FND-389688
- `p521/src/modules/silentpayments/main_impl.h:310-324` (`secp521r1_silentpayments_recipient_label_parse: memset label L315 before input read L318`) — FND-389688
- `p521/include/secp521r1.h:170-175` (`exported declaration of secp521r1_ec_pubkey_parse, ARG_NONNULL only`) — FND-389688
- `p521/include/secp521r1_silentpayments.h:107-111` (`exported declaration of secp521r1_silentpayments_recipient_label_parse`) — FND-389688
- `p521/src/test_verify.c:82-82` (`wycheproof ECDSA parse call: const vector table input, local pk`) — FND-389688
- `p521/src/test_verify.c:127-127` (`wycheproof ECDH parse call: const vector table input, local pk`) — FND-389688
- `p521/src/test_verify.c:512-512` (`label parse call: input lcache.label_ser, output local lbl2`) — FND-389688
- `p521/src/test_verify.c:605-605` (`parse call: local zero66 array into local pk_x0`) — FND-389688
- `p521/src/test_verify.c:680-680` (`parse call: local zero66 array into local pkX0`) — FND-389688
- `p521/src/test_verify.c:861-875` (`packed66 and SEC1 parse calls: local bad66/ser133 arrays into local pk_out`) — FND-389688
- `p521/src/test_verify.c:760-768` (`parse_fn assigned L760, called with NULL input at L768`) — FND-389688
- `p521/fuzz/fuzz_p521.c:74-85` (`fuzz parse calls: buf and local ser66/ser67/ser133 arrays into local pk/pk2`) — FND-389688
- `p521/fuzz/fuzz_p521.c:204-205` (`two parse calls: buf and buf plus 66 into local pk1 and pk2`) — FND-389688
- `p521/fuzz/fuzz_p521.c:233-233` (`label parse call: buf into local lbl`) — FND-389688
- `p521/src/tests.c:1-1` (`file-level search: zero calls to either public parser`) — FND-389688
- `p521/src/ctime_tests.c:1-1` (`file-level search: zero calls to either public parser`) — FND-389688
- `p521/src/tests_exhaustive.c:303-303` (`only parse-like call: internal p521_eckey_pubkey_parse_packed with local z66`) — FND-389688
- `p521/src/tests_exhaustive_order_impl.h:1-1` (`file-level search: zero calls to either public parser`) — FND-389688
- `p521/tools/gen_testdata.py:1-1` (`file-level search: zero references to either public parser`) — FND-389688

## Suggested fix for FND-388852

Add three cases beside the zeroed-key test: a valid key with `data[10] ^= 0x55`, with `data[0] |= 0x02`, and with
`data[66] |= 0x02`. Each must be rejected. In my model, each case catches exactly one of the three removals.

## Suggested fix for FND-388147

Add a negative test that calls the combine function with a zero key count inside the illegal-callback harness and asserts that the callback fires once, the function returns 0, and the output is all zero; add a second case with a NULL entry at index 1.

## Suggested fix for FND-391625

Add a verification test that combines the same pubkey twice on the real P-521 curve and checks the output against tweak_mul by 2 or create with the doubled secret key.

## Suggested fix for FND-389688

Add a test that passes the input partly inside the output object and compares it with the same bytes in a separate buffer: a 66-byte packed input starting one byte before the key object, and a 133-byte uncompressed input whose last byte is the output's first byte, plus the same case for the 66-byte label.
