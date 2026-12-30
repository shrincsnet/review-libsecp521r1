# Reproduction — Include util.h in generated curve headers and fail on unknown limb width

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/curves/p521_exhaustive_groups.h`
- `p521/src/curves/secp521r1.h`
- `p521/tools/gen_curve.py`

## Cited source locations

- `p521/src/curves/p521_exhaustive_groups.h:1-66` (`P521_EXHAUSTIVE_GROUPS_H: per order, #if defined(SECP256K1_WIDEMUL_INT128) 9-limb #else 21-limb #end`) — FND-342084
- `p521/src/group_impl.h:16-22` (`under EXHAUSTIVE_TEST_ORDER, p521_const_b and p521_ge_const_g are initialised from the header's limb`) — FND-342084
- `p521/src/curves/secp521r1.h:1-57` (`P521_CURVE_SECP521R1_H guard and unguarded SECP256K1_WIDEMUL_INT64 / #else branch`) — FND-340088
- `p521/tools/gen_curve.py:140-195` (`secp521r1.h header generator omitting util.h include and #error guard`) — FND-340088
- `p521/src/ecmult_compute_table_impl.h:7-49` (`p521_ecmult_compute_table and p521_ecmult_compute_two_tables`) — FND-340088
- `p521/src/field.h:10-34` (`util.h / curves/secp521r1.h include order and backend selection`) — FND-340088
- `p521/src/field_21x25.h:16-23` (`p521_fe and p521_fe_storage array dimensions from P521_FE_N and P521_FE_WORDS`) — FND-340088
- `p521/src/precomputed_ecmult.h:10-44` (`p521_pre_g and p521_pre_g_261 extern table declarations`) — FND-340088
- `src/util.h:315-344` (`SECP256K1_WIDEMUL_INT64 derivation from USE_FORCE_WIDEMUL_INT64 and 32-bit fallback`) — FND-340088

## Suggested fix for FND-342084

Have the generator include util.h inside the header and turn the bare #else into a check for the 32-bit
setting, with an error when neither is set.

## Suggested fix for FND-340088

In `p521/tools/gen_curve.py` (lines 140–195), emit `#include "util.h"` inside `P521_CURVE_SECP521R1_H`, replace `#else` with `#elif defined(SECP256K1_WIDEMUL_INT128)` plus `#else #error`, and regenerate `p521/src/curves/secp521r1.h`.
