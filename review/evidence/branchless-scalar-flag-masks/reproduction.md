# Reproduction — Remove comparison-derived flags and masks in scalar parse, half, csub and is_zero

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:568-587` — FND-277736
- `p521/src/scalar_impl.h:31-42` — FND-277736
- `p521/src/ecmult_const_impl.h:88-98` — FND-277736
- `p521/README.md:65-71` — FND-277736
- `src/assumptions.h:25-27` — FND-277736
- `p521/src/scalar_impl.h:89-102` — FND-280549
- `p521/src/scalar_impl.h:63-69` — FND-280549
- `p521/src/scalar_impl.h:200-205` — FND-280549
- `p521/src/scalar_impl.h:259-265` — FND-280549
- `p521/src/scalar_impl.h:281-286` — FND-280549
- `p521/src/scalar_impl.h:320-326` — FND-280549
- `p521/README.md:65-71` — FND-280549
- `src/assumptions.h:25-27` — FND-280549
- `p521/src/ctime_tests.c:92-105` — FND-280549
- `p521/src/scalar_impl.h:486-535` (`p521_scalar_is_zero and p521_scalar_negate`) — FND-147798
- `p521/src/p521_impl.h:630-642` (`secp521r1_ec_seckey_negate`) — FND-147798
- `p521/src/ecmult_gen_impl.h:155-165` (`p521_ecmult_gen_blind`) — FND-147798
- `p521/README.md:65-71` (`Constant-time secret paths claim`) — FND-147798
- `p521/src/scalar_impl.h:209-233` (`p521_scalar_set_b66, p521_scalar_set_b66_seckey`) — FND-139327
- `p521/src/scalar_impl.h:555-566` (`p521_scalar_cmov`) — FND-139327
- `p521/src/ctime_tests.c:440-535` (`run_ctime_tests`) — FND-139327
- `p521/README.md:65-71` (`Security Highlights`) — FND-139327

## Suggested fix for FND-277736

Compute the parity mask and carries with explicit branchless 16-bit/32-bit masks, and add a disassembly check rejecting secret-dependent jumps in scalar_half.

## Suggested fix for FND-280549

Form the mask from explicit 16-bit word operations without comparisons on the cond words, and add a disassembly check that rejects conditional jumps on vcond in p521_sc_csub_n on 16-bit targets.

## Suggested fix for FND-147798

Replace `return acc32 == 0;` inside `p521_scalar_is_zero` with a volatile-split arithmetic zero check (`volatile uint32_t vacc = (uint32_t)(0U - acc32); return (int)(((acc32 | vacc) >> 31) ^ 1U);`) so the compiler cannot fold `(acc32 | -acc32) >> 31` back into a branch on `acc32 == 0`. This removes every secret branch across all five optimization levels.

## Suggested fix for FND-139327

At line 218, remove the redundant `(int)(hi != 0)` check because unmasked `w[8]` already makes `p521_sc_gte_n(w)` return `1` whenever `hi != 0`. At line 230, load `overflow` and `p521_scalar_is_zero(r)` into `volatile int` locals and combine `(vov ^ 1) & (viz ^ 1)`.
