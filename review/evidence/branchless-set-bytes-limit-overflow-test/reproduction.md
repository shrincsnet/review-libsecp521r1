# Reproduction — Make the overflow test in fe set_bytes_limit branchless on all compilers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/ctime_tests.c`
- `p521/src/field_21x25_impl.h`
- `p521/src/field_9x58_impl.h`

## Cited source locations

- `p521/src/field_21x25_impl.h:191-198` (`p521_fe_impl_set_bytes_limit`) — FND-298636
- `p521/src/field_21x25_impl.h:166-183` (`p521_fe32_unpack_bytes`) — FND-298636
- `p521/src/field_impl.h:176-187` (`p521_fe_set_bytes_limit VERIFY wrapper`) — FND-298636
- `p521/src/field.h:59-60` (`release alias p521_fe_set_bytes_limit`) — FND-298636
- `p521/src/ctime_tests.c:73-90` (`constant-time field parsing test`) — FND-298636
- `src/util.h:315-343` (`WIDEMUL backend selection`) — FND-298636
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-298636
- `p521/src/field_21x25.h:13-19` (`P521_FE_M`) — FND-148242
- `p521/src/field_21x25_impl.h:191-198` (`p521_fe_impl_set_bytes_limit`) — FND-148242
- `p521/src/field.h:49-75` (`p521_fe_set_bytes_limit`) — FND-148242
- `p521/src/ctime_tests.c:73-90` (`run_field_scalar_group_ctime_tests`) — FND-148242
- `p521/src/field_9x58_impl.h:262-272` (`p521_fe_impl_set_bytes_limit`) — FND-148242
- `p521/src/field_21x25_impl.h:262-272` (`p521_fe_impl_cmov`) — FND-148242
- `p521/src/field_9x58_impl.h:262-272` (`p521_fe_impl_set_bytes_limit`) — FND-273292
- `p521/src/field_21x25_impl.h:191-198` (`p521_fe_impl_set_bytes_limit`) — FND-273292
- `p521/src/field.h:49-75` (`p521_fe_set_bytes_limit`) — FND-273292
- `p521/src/ctime_tests.c:73-90` (`run_field_scalar_group_ctime_tests`) — FND-273292
- `p521/src/field_9x58.h:12-14` (`P521_FE_M, P521_FE_TOPM`) — FND-273292
- `p521/src/field_21x25.h:13-19` (`P521_FE_M, P521_FE_TOPM`) — FND-273292
- `src/util.h:315-345` (`SECP256K1_WIDEMUL_INT128 / SECP256K1_WIDEMUL_INT64 selection`) — FND-273292
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-273292

## Suggested fix for FND-298636

Evaluate the tests through a volatile mask or compiler barrier.

## Suggested fix for FND-148242

Compute both zero/nonzero predicates through a helper splitting negation and bitwise OR across two `volatile uint32_t` loads, which gives zero data-dependent branches across all Clang Cortex-M0 and PowerPC32 `-O1`..`-Oz` builds.

## Suggested fix for FND-273292

Replace the three equality tests with explicit branchless arithmetic, such as a bitwise zero test on 32-bit halves, and add a disassembly check that rejects secret-dependent jumps here.
