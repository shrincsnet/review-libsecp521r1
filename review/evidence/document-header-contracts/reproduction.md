# Reproduction — Document alignment, callback and sender-side variable-time contracts

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/doc/silentpayments.md`
- `p521/include/secp521r1.h`
- `p521/include/secp521r1_preallocated.h`

## Cited source locations

- `p521/include/secp521r1_preallocated.h:10-31` (`secp521r1_context_preallocated_create`) — FND-112988
- `p521/src/p521_impl.h:148-171` (`secp521r1_context_preallocated_create`) — FND-112988
- `p521/include/secp521r1.h:10-19` — FND-112374
- `p521/include/secp521r1.h:144-159` — FND-112374
- `p521/src/modules/silentpayments/main_impl.h:90-125` (`p521_sp_create_output_tweak and p521_sp_create_output_pubkey`) — FND-113289
- `p521/src/modules/silentpayments/main_impl.h:270-285` (`secp521r1_silentpayments_sender_create_outputs`) — FND-113289
- `p521/doc/silentpayments.md:29-35` (`Constant-time scope (upstream parity)`) — FND-113289

## Suggested fix for FND-112988

Document the required alignment (`max_align_t` / `malloc`-like alignment) in `secp521r1_preallocated.h` (or verify/align `prealloc` at runtime) and update the audit note to reflect the missing contract.

## Suggested fix for FND-112374

Put a short warning immediately above the P-521 error handler setter. Explain that the callback reports an internal failure and that callers must not rely on continued execution or a usable result if the callback returns.

## Suggested fix for FND-113289

Qualify the audit note and `doc/silentpayments.md` to note that `sender_create_outputs` also routes `t_k` into `p521_fe_normalize_var`, or compute `t_k * G` in constant time on the sender path.
