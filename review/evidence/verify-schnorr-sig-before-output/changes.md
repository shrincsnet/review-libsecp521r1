# Changes and sources — Verify Schnorr signature in a temporary buffer before writing to output

Today the signing function writes r_enc and s into the caller's sig132 buffer and declassifies it before running self-verification. The output is zeroed only afterward if verification fails. The change reorders this so the caller's buffer is touched only on success, which matches the verify-first order in the Lean model.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/schnorrsig/main_impl.h` | Sign now assembles and self-verifies the signature in a local buffer, copies to sig132 only on success (zeroing it on failure), and clears the local buffer on exit. | [FND-377711](https://shrincs.review/findings/FND-377711/) |