# Reproduction — Rewrite 9x58 normalizes_to_zero equality tests without compiler-lowered branches

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_9x58_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:139-157` (`p521_fe_impl_normalizes_to_zero`) — FND-273981
- `p521/src/field_impl.h:25-34` (`p521_fe_equal`) — FND-273981
- `p521/src/field_impl.h:112-117` (`p521_fe_normalizes_to_zero`) — FND-273981
- `p521/src/field_9x58.h:12-14` (`P521_FE_M, P521_FE_TOPM`) — FND-273981
- `src/util.h:315-345` (`SECP256K1_WIDEMUL_INT128 / SECP256K1_WIDEMUL_INT64 selection`) — FND-273981
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-273981
- `p521/src/field_9x58_impl.h:139-157` (`p521_fe_impl_normalizes_to_zero (9x58)`) — FND-183197
- `p521/src/field_9x58.h:12-14` (`P521_FE_M, P521_FE_TOPM (9x58)`) — FND-183197
- `p521/src/field_21x25_impl.h:111-130` (`p521_fe_impl_normalizes_to_zero (21x25)`) — FND-183197
- `p521/src/group_impl.h:749-810` (`p521_gej_impl_add_ge call sites at 776 and 804`) — FND-183197
- `p521/src/ecmult_gen_impl.h:94-154` (`p521_ecmult_gen_blind call site at line 151`) — FND-183197
- `p521/README.md:65-71` (`Constant-time secret paths claim`) — FND-183197
- `p521/src/ctime_tests.c:116-129` (`run_field_scalar_group_ctime_tests tainted add_ge`) — FND-183197
- `src/util.h:315-344` (`WIDEMUL selection macros (USE_FORCE_WIDEMUL_INT128_STRUCT, INT64)`) — FND-183197
- `p521/src/field.h:28-34` (`field_9x58.h vs field_21x25.h backend include selection`) — FND-183197

## Suggested fix for FND-273981

Replace the three tests with explicit branchless arithmetic on 32-bit halves and add a disassembly check that rejects conditional jumps in this function on SH.

## Suggested fix for FND-183197

Pass the combined equality test through `volatile uint32_t` barriers before folding it to 0 or 1, as proposed for the 21×25 case, so Clang keeps the result in a register instead of branching on a condition-register bit.
