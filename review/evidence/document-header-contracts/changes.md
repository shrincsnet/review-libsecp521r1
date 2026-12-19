# Changes and sources — Document alignment, callback and sender-side variable-time contracts

secp521r1_preallocated.h says nothing about required buffer alignment, although the implementation casts and stores without checking. secp521r1.h lacks the companion header's warning about relying on execution after an error callback returns. doc/silentpayments.md justifies variable-time normalization with a scanner-only rationale, but the sender path also routes t_k into p521_fe_normalize_var.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/include/secp521r1_preallocated.h` | Documents that preallocated create and clone buffers must be malloc-aligned (max_align_t). | [FND-112988](https://shrincs.review/findings/FND-112988/) |
| `p521/include/secp521r1.h` | Adds a warning above the error callback setter that callers cannot rely on continued execution if the callback returns. | [FND-112374](https://shrincs.review/findings/FND-112374/) |
| `p521/doc/silentpayments.md` | Notes that the sender path also feeds t_k into variable-time normalization, not just the scanner. | [FND-113289](https://shrincs.review/findings/FND-113289/) |