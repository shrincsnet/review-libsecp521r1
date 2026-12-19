# Changes and sources — Make Silent Payments error and empty-input behavior match the header

The sender header promises that outputs are zeroed on error, but three early checks (unbuilt context, NULL recipients, NULL output pointer) return before the zeroing loop. The recipient scan header allows null arrays for a zero count but does not say the call then fails with zero matches. This PR aligns code and docs and adds tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/silentpayments/main_impl.h` | Zero all non-NULL generated outputs before the context, recipients and output-pointer checks so early illegal-argument returns honor the documented zeroing. | [FND-108602](https://shrincs.review/findings/FND-108602/) |
| `p521/include/secp521r1_silentpayments.h` | Clarify the sender zeroing guarantee and document that scanning an empty output list returns 0 with a zero match count. | [FND-108602](https://shrincs.review/findings/FND-108602/) · [FND-112413](https://shrincs.review/findings/FND-112413/) |