# Reproduction — Zero volatile secret-derived locals before returning from scalar helpers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_impl.h`
- `p521/src/scalar_low_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:568-587` (`p521_scalar_half`) — FND-165351
- `p521/src/ecmult_const_impl.h:60-124` (`p521_ecmult_const`) — FND-165351
- `p521/src/eckey_impl.h:130-139` (`p521_eckey_pubkey_tweak_mul`) — FND-165351
- `p521/src/p521_impl.h:728-749` (`secp521r1_ec_pubkey_tweak_mul`) — FND-165351
- `p521/src/modules/silentpayments/main_impl.h:69-88` (`p521_sp_create_shared_secret`) — FND-165351
- `p521/README.md:74-75` (`Explicit stack scrubbing statement`) — FND-165351
- `src/util.h:238-276` (`secp256k1_memclear_explicit`) — FND-165351
- `p521/src/scalar_impl.h:523-566` (`p521_scalar_negate (L524 volatile vnonzero), p521_scalar_cond_negate (L537-544), and p521_scalar_cmo`) — FND-171642
- `p521/src/scalar_impl.h:226-233` (`p521_scalar_set_b66_seckey: calls p521_scalar_cmov(r, &p521_scalar_zero, !valid) at L231`) — FND-171642
- `p521/src/ecmult_gen_impl.h:154-173` (`p521_ecmult_gen_blind: passes p521_scalar_is_zero(&b) to p521_scalar_cmov at L157 and scrubs locals `) — FND-171642
- `p521/src/modules/schnorrsig/main_impl.h:251-338` (`secp521r1_adaptor_adapt (L262) and secp521r1_adaptor_extract (L307 p521_scalar_negate, L316 p521_sca`) — FND-171642
- `p521/src/p521_impl.h:600-758` (`secp521r1_ec_pubkey_create_helper, _seckey_negate, _seckey_tweak_{add,mul}, and _context_randomize`) — FND-171642
- `p521/src/ecmult_const_impl.h:60-124` (`p521_ecmult_const: direct answer confirming pre[] and zr[] explicit clear at L122-123`) — FND-171642
- `p521/src/ctime_tests.c:92-104` (`ctime_tests: secret-tainted calls to p521_scalar_negate (L100) and p521_scalar_cond_negate (L102)`) — FND-171642
- `p521/src/ctime_tests.c:185-195` (`ctime_tests: secret-tainted seckey_negate (L187-189) and seckey_tweak_{add,mul} (L190-195)`) — FND-171642
- `p521/src/ctime_tests.c:254-267` (`ctime_tests: secret-tainted adaptor_extract calls (L256, L262)`) — FND-171642
- `p521/README.md:74-75` (`Security Highlights: Explicit stack scrubbing via secp256k1_memclear_explicit`) — FND-171642

## Suggested fix for FND-165351

Add `vodd = 0;` right after line 585 in `p521/src/scalar_impl.h` to force a strict C89 volatile zeroing store before returning.

## Suggested fix for FND-171642

Add `vflag = 0;` before returning from `p521_scalar_cmov` (and `p521/src/scalar_low_impl.h`, line 200) and `vnonzero = 0;` before returning from `p521_scalar_negate`. Direct stores to `volatile` locals cannot be elided and compile cleanly under strict C89 `-Werror`.
