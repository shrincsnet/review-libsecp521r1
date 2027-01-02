# Reproduction — Add Schnorr verify vectors where the nonce point equals P or -P

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/p521_impl.h:857-891` (`p521_schnorr_verify_equation: Antipa branch, half_gcd guard and fallback`) — FND-390058
- `p521/src/ecmult_impl.h:385-487` (`p521_ecmult_verify_antipa: per-point tables and the four optional additions`) — FND-390058
- `p521/src/group_impl.h:586-615` (`p521_gej_impl_add_ge_var: equal-point doubling and infinity branches`) — FND-390058
- `p521/src/scalar_impl.h:861-881` (`p521_scalar_half_gcd: runtime post-check v*e == +-u (mod n)`) — FND-390058
- `p521/src/test_verify.c:236-243` (`schnorrsig sign and verify against the roasbeef signature vector`) — FND-390058
- `p521/src/testdata/roasbeef_vectors.h:46-63` (`p521_rv_shake_public and p521_rv_shake_signature`) — FND-390058

## Suggested fix for FND-390058

Add a vector fixing a key and message, with e over packed66(P) and the message, s = (1+e)*sk for R = P and s = (e-1)*sk for R = -P; assert verify returns 1, and 0 for one s changed by one.
