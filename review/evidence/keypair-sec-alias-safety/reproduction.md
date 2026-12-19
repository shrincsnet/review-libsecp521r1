# Reproduction — Make secp521r1_keypair_sec safe when output aliases the keypair

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/include/secp521r1_extrakeys.h`
- `p521/src/modules/extrakeys/main_impl.h`

## Cited source locations

- `p521/src/modules/extrakeys/main_impl.h:64-71` (`secp521r1_keypair_sec`) — FND-113814
- `p521/include/secp521r1_extrakeys.h:23-27` (`secp521r1_keypair_sec declaration`) — FND-113814

## Suggested fix for FND-113814

Only zero `seckey66` on error (after `ARG_CHECK(keypair != NULL)`), use `memmove` for the 66-byte copy, or explicitly document non-overlapping buffers in `secp521r1_extrakeys.h`.
