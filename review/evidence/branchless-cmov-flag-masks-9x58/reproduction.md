# Reproduction — Build 9x58 cmov and storage_cmov flag masks without a compare on the flag

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_9x58_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:339-349` (`p521_fe_impl_cmov`) — FND-286274
- `p521/src/field_21x25_impl.h:262-272` (`p521_fe_impl_cmov`) — FND-286274
- `p521/src/field_impl.h:279-288` (`p521_fe_cmov (VERIFY wrapper)`) — FND-286274
- `p521/src/field.h:62-123` (`p521_fe_* aliases and prototypes`) — FND-286274
- `src/util.h:315-344` (`USE_FORCE_WIDEMUL_INT128_STRUCT and WIDEMUL_INT64 fallback selection`) — FND-286274
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-286274
- `p521/src/ecmult_gen_impl.h:81-92` (`p521_ecmult_gen sign and p521_fe_cmov call`) — FND-286274
- `p521/src/ecmult_const_impl.h:41-58` (`p521_ecmult_const_table_get`) — FND-286274
- `p521/src/field_9x58_impl.h:359-370` (`p521_fe_storage_cmov`) — FND-282925
- `p521/src/field_21x25_impl.h:312-323` (`p521_fe_storage_cmov`) — FND-282925
- `p521/src/group_impl.h:858-861` (`p521_ge_storage_cmov`) — FND-282925
- `p521/src/ecmult_gen_impl.h:81-88` (`p521_ecmult_gen abs and p521_ge_storage_cmov scan`) — FND-282925
- `p521/src/field_impl.h:13-19` (`9x58 / 21x25 backend selection`) — FND-282925
- `src/util.h:315-318` (`USE_FORCE_WIDEMUL_INT128_STRUCT`) — FND-282925
- `p521/src/ctime_tests.c:171-180` (`ec_pubkey_create constant-time test`) — FND-282925
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-282925
- `src/assumptions.h:25-27` (`UINT_MAX <= UINT32_MAX allows 16-bit int`) — FND-282925
- `p521/src/field_9x58_impl.h:339-349` (`p521_fe_impl_cmov`) — FND-288042
- `p521/src/field_impl.h:280-288` (`p521_fe_cmov wrapper`) — FND-288042
- `p521/src/field.h:28-31` (`field widemul include selection`) — FND-288042
- `p521/src/ecmult_gen_impl.h:82-92` (`secret sign digit and p521_fe_cmov call`) — FND-288042
- `src/util.h:315-346` (`WIDEMUL selection macros`) — FND-288042
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-288042
- `p521/src/field_9x58_impl.h:359-370` (`p521_fe_storage_cmov`) — FND-287390
- `p521/src/field_21x25_impl.h:312-323` (`p521_fe_storage_cmov`) — FND-287390
- `p521/src/field.h:119` (`p521_fe_storage_cmov prototype`) — FND-287390
- `p521/src/group_impl.h:858-861` (`p521_ge_storage_cmov`) — FND-287390
- `p521/src/ecmult_gen_impl.h:86-88` (`p521_ge_storage_cmov call in COMB_POINTS loop`) — FND-287390
- `src/util.h:315-318` (`USE_FORCE_WIDEMUL_INT128_STRUCT selection`) — FND-287390
- `p521/README.md:65-71` (`Constant-time secret paths`) — FND-287390

## Suggested fix for FND-286274

Build the masks in explicit 16-bit words with `SUBC`/`BIT` as the 21x25 mask does, or document the forced 9x58 build as not constant-time here; add a disassembly check.

## Suggested fix for FND-282925

Form the mask from 16-bit pieces with arithmetic that cannot lower to a compare on the flag, as p521_u64_addc does in p521/src/scalar_impl.h.

## Suggested fix for FND-288042

Compute the mask without a 64-bit add on 32-bit targets, for example `mask0 = (uint64_t)0 - (uint64_t)(vflag & 1)`.

## Suggested fix for FND-287390

Use the 21x25 backend on this target, or force the flag into 16-bit pieces with explicit masks so the compiler cannot branch on its zero test.
