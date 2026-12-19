# Reproduction — Tighten field storage verification and correct normalization and modinv bound comments

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_21x25_impl.h`
- `p521/src/field_9x58_impl.h`
- `p521/src/modinv64.h`
- `p521/src/modinv64_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:220-230` (`field_9x58_impl.h`) — FND-115955
- `p521/src/field_21x25_impl.h:294-310` (`field_21x25_impl.h`) — FND-115955
- `p521/src/field_impl.h:298-302` (`field_impl.h`) — FND-115955
- `p521/src/field_21x25.h:26-32` (`field_21x25.h`) — FND-115955
- `p521/src/field_9x58_impl.h:49-61` (`field_9x58_impl.h`) — FND-115609
- `p521/src/modinv64_impl.h:111` (`modinv64_impl.h`) — FND-115718
- `p521/src/modinv64.h:25-26` (`modinv64.h`) — FND-115718
- `p521/include/secp521r1.h:62` (`secp521r1.h`) — FND-115718
- `p521/src/curves/secp521r1.h:62` (`secp521r1.h`) — FND-115718

## Suggested fix for FND-115955

Check that all bits above bit 520 in the top storage word are zero before masking, or assert the unused high bits are clear inside the storage verification check.

## Suggested fix for FND-115609

Update the documented pass-one upper bound for the top limb to the mask plus twice the magnitude minus one, and note that all-maximal inputs do not maximize the intermediate top limb.

## Suggested fix for FND-115718

Document the tight lower bound that the modulus must be at least two to the 496, and update the review to replace the false no-minimum claim.
