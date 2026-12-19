# Recorded evidence — Document alignment, callback and sender-side variable-time contracts

Question: Should the public headers and Silent Payments doc state the preallocated alignment requirement, the error-callback return warning, and the sender-path variable-time use of t_k?

## FND-112988 — Preallocated P-521 context header states no alignment contract

- Severity: **informational** · Reviews: 3
- Full record: [FND-112988](https://shrincs.review/findings/FND-112988/)

GRV-073053 (L4-5, L25) claims context_preallocated_create follows libsecp256k1's alignment contract requiring an aligned buffer. In fact, secp521r1_preallocated.h (L1-36) has zero alignment documentation, and p521_impl.h (L165-169) casts void* and stores without checking alignment.

### What is happening

No such alignment contract is stated anywhere in `p521/include/secp521r1_preallocated.h` (lines 1–36): the header contains only bare function declarations with zero documentation comments. Meanwhile, `secp521r1_context_preallocated_create` (`p521_impl.h:148–171`) checks only `prealloc == NULL` (`L153`), casts `ret = (secp521r1_context *)prealloc` (`L165`), and immediately performs unchecked typed struct stores (`L166–169`). A caller allocating a stack `unsigned char` array of `secp521r1_context_preallocated_size(flags)` bytes violates no documented precondition yet hits misaligned-pointer undefined behavior.

### Why it matters

Callers using `malloc` receive `max_align_t`-aligned memory, so heap-allocated buffers work in practice; however, claiming an existing alignment contract exists in the P-521 preallocated API is inaccurate.

## FND-112374 — P-521 header leaves error callback return behavior unspecified

- Severity: **informational** · Reviews: 2
- Full record: [FND-112374](https://shrincs.review/findings/FND-112374/)

The P-521 header gives the error and illegal argument callbacks the same type. It omits the companion header’s warning that a caller cannot count on normal execution after an internal error handler returns. Add that warning beside the error handler declaration.

### What is happening

A function with no return value can still return control to its caller. The P-521 declaration gives no guidance about doing so. The companion header warns that the program can behave unpredictably if the internal error handler returns.

### Why it matters

An integrator could write a handler that logs the message, returns and then expects the operation to report an ordinary failure. The declaration alone gives no reason to question that expectation. The companion warning tells the reader why relying on that recovery path is a mistake.

## FND-113289 — Silent Payments sender t_k is undocumented input to normalize_var

- Severity: **informational** · Reviews: 3
- Full record: [FND-113289](https://shrincs.review/findings/FND-113289/)

GRV-073265 (L5-6, L42) dismisses Silent Payments t_k reaching p521_fe_normalize_var as documented out-of-scope in doc/silentpayments.md:29-35. That doc's rationale is scanner-only, whereas sender_create_outputs (L278 -> L116) also routes sender t_k through eckey_pubkey_tweak_add to normalize_var.

### What is happening

The rationale in `doc/silentpayments.md:29–35` is strictly **scanner-only**: it explains that `t_k` is declassified before variable-time `eckey_pubkey_tweak_add` "because matching outputs are already branched on by the scanner; deployments that require hiding `t_k` from a local timing observer should treat scanning as sensitive." However, `p521_sp_create_output_tweak` (`L90–110`) is also called by the **sender** path: `secp521r1_silentpayments_sender_create_outputs` (`L278`) -> `p521_sp_create_output_pubkey` (`L116`) -> `p521_eckey_pubkey_tweak_add` -> `p521_ge_set_gej_var` -> `p521_fe_inv_var` -> `p521_fe_normalize_var` (`field_21x25_impl.h:383`, `field_9x58_impl.h:420`). On the sender side, `t_k` is neither public nor subject to scanner output-matching branches.

### Why it matters

Leaking `t_k` on the sender side links the sender's payment to the recipient output (`B_spend + t_k * G`) without any scanner branch being present; treating sender `t_k` as a documented public/scanner exception overstates `doc/silentpayments.md`.
