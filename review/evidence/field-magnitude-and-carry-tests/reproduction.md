# Reproduction — Add field tests that actually exercise high-magnitude carry paths and sqr(2^520)

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`

## Cited source locations

- `p521/src/tests.c:135-162` (`Worst-case magnitude bounds stress test and get_bounds(8) inputs`) — FND-174451
- `p521/src/tests.c:50-99` (`p521_fe_vecs multiply and square loop over normalized byte vectors`) — FND-174451
- `p521/src/field_9x58_impl.h:35-41` (`p521_fe_impl_get_bounds limb ceilings`) — FND-174451
- `p521/src/field_impl.h:255-279` (`p521_fe_mul and p521_fe_sqr magnitude-8 input contract`) — FND-174451
- `p521/src/curves/secp521r1_field_mul.h:117-118` (`p521_fe_mul_inner final fold carry into t1`) — FND-174451
- `p521/src/tests.c:101-162` (`the boundary checks and the block announcing a worst-case magnitude stress test`) — FND-143818
- `p521/src/field_9x58_impl.h:35-41` (`the bounds helper, which fills every limb with twice its argument times the mask`) — FND-143818
- `p521/src/field_impl.h:87-93` (`the normalising wrapper, which sets the magnitude itself between two verification brackets`) — FND-143818
- `p521/fuzz/fuzz_p521.c:57-62` (`the harness entry point, which reaches the library only through public calls`) — FND-143818
- `p521/src/tests.c:109-112` (`tests.c`) — FND-118755
- `p521/src/field_9x58_impl.h:244-271` (`field_9x58_impl.h`) — FND-118755
- `p521/src/field_9x58.h:12-14` (`field_9x58.h`) — FND-118755
- `p521/src/curves/secp521r1.h:39` (`secp521r1.h`) — FND-118755
- `p521/src/tests.c:77-79` (`tests.c`) — FND-118608
- `p521/src/testdata/secp521r1.h:13` (`secp521r1.h`) — FND-118608
- `p521/src/test_verify.c:658-661` (`test_verify.c`) — FND-118608

## Suggested fix for FND-174451

Add a white-box field test that sets a magnitude-8 `p521_fe` directly to `n[0] = 16M-1`, `n[1..7] = 16M`, `n[8] = 16*TOPM`, then multiplies and squares it under VERIFY. It should require the normalized result 1 (since `(16p-1)^2 = 1 mod p`) and the raw post-fold `t1 = M+1`, against residue 0 and `t1 = M` for `get_bounds(8)`.

## Suggested fix for FND-143818

An operand at high magnitude that is not a multiple of the modulus.

## Suggested fix for FND-118755

Remove the nine-limb cascade coverage claim, add a dedicated test that actually overflows the lowest limb through all nine limbs, and assert that p plus one reduces to one.

## Suggested fix for FND-118608

Update the coverage record to note the missing direct squaring test, and optionally add a field test vector with two to the power of 520 as the first operand.
