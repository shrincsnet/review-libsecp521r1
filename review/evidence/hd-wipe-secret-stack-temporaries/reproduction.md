# Reproduction — Wipe leftover secret scalars and chain codes in HD functions

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/hd/main_impl.h`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:139-255` (`secp521r1_hd_derive_priv (L139-209, clears at L199-207), secp521r1_hd_derive_pub (L211-255, t at L21`) — FND-120014
- `p521/README.md:74-75` (`Security Highlights: Explicit stack scrubbing`) — FND-120014
- `p521/src/modules/hd/main_impl.h:139-159` (`secp521r1_hd_derive_priv`) — FND-127402
- `p521/src/scalar_impl.h:151-153` (`p521_scalar_clear`) — FND-127402
- `p521/src/scalar_impl.h:209-232` (`p521_scalar_set_b66 and p521_scalar_set_b66_seckey`) — FND-127402
- `p521/README.md:74-75` (`Explicit stack scrubbing`) — FND-127402
- `p521/src/modules/hd/main_impl.h:341-354` (`secp521r1_hd_xpub_parse`) — FND-127629
- `p521/src/modules/hd/main_impl.h:11-21` (`extended key layout`) — FND-127629
- `p521/src/modules/hd/main_impl.h:306-326` (`secp521r1_hd_xpriv_parse`) — FND-127629
- `p521/README.md:74-75` (`Explicit stack scrubbing`) — FND-127629
- `p521/fuzz/fuzz_p521.c:153-168` (`case 4 HD parse`) — FND-127629

## Suggested fix for FND-120014

Clear `t` before both returns, as line 201 does in `secp521r1_hd_derive_priv`. Clearing `out` and `key_id` as well would make the two functions alike.

## Suggested fix for FND-127402

Load the scalar only when the depth byte is below 255, and wipe every temporary that load creates on the early return. Test that depth 255 returns 0 without those words left on the stack.

## Suggested fix for FND-127629

Wipe `tmp` with `secp256k1_memclear_explicit` on every return from `secp521r1_hd_xpub_parse`, including failure, as `secp521r1_hd_xpriv_parse` does.
