# Changes and sources — Correct Silent Payments rejection probability and document sender early-exit behavior

The docs and header give the masked-hash rejection probability as (2^521 - n) / 2^521, but the code also rejects 0, so the rejected set has 2^521 - n + 1 values. The sender header should also state that it stops at the first invalid seckey or keypair, skips later entries and returns no index. Both are documentation-only edits.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/doc/silentpayments.md` | Give the exact rejection probability (zero is rejected too) and document that the sender stops at the first invalid key. | [FND-160588](https://shrincs.review/findings/FND-160588/) · [FND-132446](https://shrincs.review/findings/FND-132446/) |
| `p521/include/secp521r1_silentpayments.h` | Correct the rejection probability in the module comment and describe the sender's first-invalid early return in its contract. | [FND-160588](https://shrincs.review/findings/FND-160588/) · [FND-132446](https://shrincs.review/findings/FND-132446/) |