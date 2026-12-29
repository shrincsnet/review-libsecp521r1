# Reproduction — Zeroize remaining secret locals in modinv32/modinv64 constant-time inversion

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modinv32_impl.h`
- `p521/src/modinv64_impl.h`

## Cited source locations

- `p521/src/modinv32_impl.h:59-105` (`p521_modinv32_normalize_30: volatile cond_add and vcond_negate declared and used; only v cleared at `) — FND-205414
- `p521/src/modinv32_impl.h:75-83` (`writes cond_add from the top limb and vcond_negate from sign, then copies to cond_negate`) — FND-205414
- `p521/src/modinv32_impl.h:98-105` (`return path: copies v to r, clears only v at L102`) — FND-205414
- `p521/src/modinv32_impl.h:397-437` (`p521_modinv32: constant-time caller passes f.v[last] as sign at L430 and clears d,e,f,g,t at L432-43`) — FND-205414
- `p521/src/modinv32_impl.h:485-494` (`p521_modinv32_var: passes f.v[len - 1] as sign at L492`) — FND-205414
- `p521/README.md:74-75` (`Explicit stack scrubbing: secret temporaries wiped via secp256k1_memclear_explicit`) — FND-205414
- `p521/src/field_21x25_impl.h:369-378` (`p521_fe_impl_inv calls p521_modinv32 on a field element at L374`) — FND-205414
- `p521/src/scalar_impl.h:466-474` (`p521_scalar_inverse calls p521_modinv32 on a scalar at L470`) — FND-205414
- `p521/src/modinv64_impl.h:88-134` — FND-180204
- `p521/src/modinv64_impl.h:527-534` — FND-180204
- `p521/README.md:74-75` — FND-180204
- `src/util.h:237-276` — FND-180204
- `p521/src/modinv64_impl.h:499` (`modinv64_impl.h`) — FND-122391
- `p521/src/modinv32_impl.h:404` (`modinv32_impl.h`) — FND-122391
- `p521/README.md:74-75` (`README.md`) — FND-122391

## Suggested fix for FND-205414

Assign zero to cond_add, vcond_negate and cond_negate before returning, beside the existing memclear of v; the volatile qualifier forces the clearing stores.

## Suggested fix for FND-180204

Clear cond_negate through a mechanism the compiler cannot remove: declare it volatile and assign zero before return, or pass its address to secp256k1_memclear_explicit alongside the existing scrubs. A plain cond_negate = 0 on a non-volatile local is not sufficient.

## Suggested fix for FND-122391

Explicitly zeroize zeta using the library's constant-time clear helper inside the cleanup blocks of both the 64-bit and 32-bit constant-time modular inversion functions before returning.
