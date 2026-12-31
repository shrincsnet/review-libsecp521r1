# Reproduction — Add boundary tests for 66-byte scalar overflow and wide reduction

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`

## Cited source locations

- `p521/src/tests.c:294-336` — FND-207554
- `p521/src/test_verify.c:791-815` — FND-207554
- `p521/src/tests_exhaustive.c:73-86` — FND-207554
- `p521/src/tests_exhaustive.c:240-258` — FND-207554
- `p521/src/tests_exhaustive_order_impl.h:74-116` — FND-207554
- `p521/fuzz/fuzz_p521.c:1-315` — FND-207554
- `p521/src/scalar_impl.h:73-102` — FND-207554
- `p521/src/scalar_impl.h:176-233` — FND-207554
- `p521/src/curves/secp521r1.h:59-65` — FND-207554
- `p521/src/testdata/secp521r1.h:28-53` — FND-207554
- `p521/src/tests.c:294-336` (`scalar boundary vectors (n, n-1, 0, 2^521, 0xff^66)`) — FND-210570
- `p521/src/scalar_impl.h:176-207` (`p521_scalar_set_b66_wide`) — FND-210570

## Suggested fix for FND-207554

Add a direct boundary case: pass the same 0x02-leading buffer to p521_scalar_set_b66 with an overflow pointer, assert overflow == 1, and compare the scalar with the existing residue value.

## Suggested fix for FND-210570

Add k times n for k of 2, 3, 127 and 128 as 66-byte inputs to the boundary block, checking the wide reduction gives zero for each.
