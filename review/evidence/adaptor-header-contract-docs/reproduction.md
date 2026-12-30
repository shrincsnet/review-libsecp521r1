# Reproduction — Document adaptor adapt output and extract NULL-adaptor-point requirements

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_schnorrsig.h`

## Cited source locations

- `p521/include/secp521r1_schnorrsig.h:57-63` (`secp521r1_adaptor_adapt`) — FND-121092
- `p521/src/test_verify.c:1051-1072` (`test_negative_and_boundary_apis`) — FND-121092
- `p521/src/modules/schnorrsig/main_impl.h:251-273` (`secp521r1_adaptor_adapt`) — FND-121092
- `p521/src/scalar_impl.h:209-232` (`p521_scalar_set_b66`) — FND-121092
- `p521/include/secp521r1_schnorrsig.h:11-14` (`SECP521R1_SCHNORRSIG_BYTES`) — FND-121092
- `p521/include/secp521r1_schnorrsig.h:65-73` — FND-289015
- `p521/src/modules/schnorrsig/main_impl.h:276-338` — FND-289015

## Suggested fix for FND-121092

State that return 1 writes packed66(R) and BE66(s), including 66 zero bytes when s is 0, and that return 0 means z or t was rejected and all 132 output bytes were set to zero.

## Suggested fix for FND-289015

Add one sentence to the API comment in p521/include/secp521r1_schnorrsig.h, lines 65-66, noting that passing NULL skips the t * G == adaptor_point check and that callers must verify both sig132 and presig132 beforehand.
