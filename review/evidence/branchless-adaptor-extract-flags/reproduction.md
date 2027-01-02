# Reproduction — Harden range-flag combination in secp521r1_adaptor_extract against Clang -Oz branching

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modules/schnorrsig/main_impl.h`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:305-309` (`secp521r1_adaptor_extract validity conjunction branch`) — FND-400428

## Suggested fix for FND-400428

Pass the three flags through volatile ints and combine them with 1 ^ flag instead of !flag, the remedy already on record for this line on other targets. Not retested here on x86.
