# Reproduction — Add a CI job that builds with VERIFY and memory checking together

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/ci/ci.sh`

## Cited source locations

- `src/checkmem.h:44-115` (`SECP256K1_CHECKMEM_CHECK_VERIFY expansion`) — FND-180608
- `p521/src/field_21x25_impl.h:262-272` (`p521_fe_impl_cmov destination check`) — FND-180608
- `p521/src/field_9x58_impl.h:339-349` (`p521_fe_impl_cmov destination check`) — FND-180608

## Suggested fix for FND-180608

Add one job, or one matrix row, that builds the tests with VERIFY together with MSan, or with VERIFY and VALGRIND under valgrind, for each field backend. The driver already runs the main tests with caller flags, so passing VERIFY in the MSan rows would suffice.
