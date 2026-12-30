# Reproduction — Correct README build-flag and stack-usage claims

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/README.md`

## Cited source locations

- `p521/README.md:72-73` (`Zero floating-point / strict C89`) — FND-120620
- `p521/src/curves/secp521r1.h:33-57` (`P521_FE_P_LIMBS`) — FND-120620
- `p521/src/field_9x58.h:13-14` (`P521_FE_M`) — FND-120620
- `p521/README.md:92-117` (`Embedded & Low-Stack Targets: table of frames and peak call-chain stack depth`) — FND-120707
- `p521/src/modules/schnorrsig/main_impl.h:29-209` (`secp521r1_schnorrsig_sign (self-verification at L72-78), secp521r1_adaptor_presign (L184-189)`) — FND-120707
- `p521/src/ecmult_impl.h:385-489` (`p521_ecmult_verify_antipa (the largest frame of the chain)`) — FND-120707
- `p521/README.md:98-117` (`Embedded & Low-Stack Targets: frame rows and peak call-chain rows`) — FND-124793
- `p521/src/ecmult_impl.h:43-80` (`p521_ecmult_odd_multiples_table`) — FND-124793
- `p521/src/ecmult_impl.h:176-212` (`p521_ecmult`) — FND-124793

## Suggested fix for FND-120620

Add `-Wno-long-long -Wno-unused-function` to the flag list in the README, or say that the claim covers the
public headers, which do compile cleanly with the flags as written.

## Suggested fix for FND-120707

Add rows for signing and pre-signing (own frame plus the verification chain), or say under the table that both end with a verification.

## Suggested fix for FND-124793

Replace the three peak rows with measured figures, or add the frames below the last function each row
names (for `p521_ecmult`: its table routine, the point addition and the field multiplication). Otherwise
describe the rows as sums of the named frames, not as peak depth including callees.
