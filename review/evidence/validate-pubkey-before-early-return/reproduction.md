# Reproduction — Load and validate pubkeys before early-returning on bad tweak or signature

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/schnorrsig/main_impl.h`
- `p521/src/p521_impl.h`

## Cited source locations

- `p521/src/p521_impl.h:694-749` (`secp521r1_ec_pubkey_tweak_add and secp521r1_ec_pubkey_tweak_mul`) — FND-394003
- `p521/src/modules/schnorrsig/main_impl.h:100-125` (`secp521r1_schnorrsig_verify`) — FND-394003
- `p521/src/modules/schnorrsig/main_impl.h:211-249` (`secp521r1_adaptor_preverify`) — FND-394003
- `p521/src/scalar_impl.h:209-224` (`p521_scalar_set_b66 overflow for top 7 bits set or value >= n`) — FND-394953
- `p521/src/p521_impl.h:40-45` (`ARG_CHECK calls ctx->illegal_callback and returns 0`) — FND-394953
- `p521/src/p521_impl.h:259-272` (`secp521r1_pubkey_load rejects zeroed, out-of-range, and off-curve pubkeys`) — FND-394953
- `p521/src/p521_impl.h:684-749` (`secp521r1_ec_pubkey_tweak_add loads pubkey first; secp521r1_ec_pubkey_tweak_mul short-circuits the l`) — FND-394953
- `p521/include/secp521r1.h:148-152` (`secp521r1_context_set_illegal_callback declaration with no semantics comment`) — FND-394953
- `p521/include/secp521r1.h:311-327` (`secp521r1_ec_pubkey_tweak_add and secp521r1_ec_pubkey_tweak_mul declarations with no order comment`) — FND-394953
- `p521/src/test_verify.c:753-778` (`illegal-argument callback counting test omitting both pubkey tweak functions`) — FND-394953
- `p521/src/test_verify.c:817-838` (`tweak boundary checks with valid pubkeys only`) — FND-394953

## Suggested fix for FND-394003

Call `secp521r1_pubkey_load` unconditionally before checking tweak overflow or parsing untrusted signature bytes, and combine multiple key loads with `&=` instead of short-circuiting boolean operators.

## Suggested fix for FND-394953

Load the pubkey before checking tweak overflow in `tweak_mul`, matching
`tweak_add`, or document the differing order in the header; add a test
combining an invalid pubkey with an overflowing tweak for both
functions, counting callback invocations.
