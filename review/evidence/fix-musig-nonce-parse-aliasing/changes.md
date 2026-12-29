# Changes and sources — Parse MuSig nonces before clearing the output buffer

Both parsers zero the 268-byte output before reading the 132-byte input. If the input aliases the output, the input is wiped and parse returns success with two (0, sqrt(b)) points. The fix is to decode into local points first and clear or write the output afterwards, with a test.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/musig/main_impl.h` | Wrap the pubnonce and aggnonce parsers so the input is copied to a local buffer before the original code clears the output nonce. | [FND-160409](https://shrincs.review/findings/FND-160409/) · [FND-178421](https://shrincs.review/findings/FND-178421/) |
| `p521/src/test_verify.c` | Add a test that parses with the input aliasing the output nonce data for both parsers and checks the result matches a non-aliased parse. | [FND-160409](https://shrincs.review/findings/FND-160409/) · [FND-178421](https://shrincs.review/findings/FND-178421/) |