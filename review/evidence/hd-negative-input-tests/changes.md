# Changes and sources — Add negative-input and output-zeroing tests for HD seckey and serialization APIs

The failure and zeroing branches of xpub_pubkey, xpriv_serialize, xpriv_seckey and xpub_serialize are never run by any test. Add tests that pre-fill outputs with sentinel bytes and feed zeroed, malformed, wrong-version and NULL inputs. Each test asserts a return of 0 and a zeroed output.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds test_hd_negative_inputs, which feeds malformed, all-zero, out-of-range and NULL inputs to the HD seckey/pubkey/serialize functions and checks for a 0 return and zeroed outputs; it is called from the existing HD test flow. | [FND-120340](https://shrincs.review/findings/FND-120340/) · [FND-120691](https://shrincs.review/findings/FND-120691/) · [FND-122409](https://shrincs.review/findings/FND-122409/) · [FND-122435](https://shrincs.review/findings/FND-122435/) |