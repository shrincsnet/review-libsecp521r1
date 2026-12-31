# Reproduction — Restore function contracts in the port's field, group and scalar headers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field.h`
- `p521/src/group.h`
- `p521/src/scalar.h`

## Cited source locations

- `p521/src/field.h:80-128` (`the 34 function declarations, none with a comment; fe_mul and fe_sqr at L111-112`) — FND-352735
- `p521/src/field_impl.h:255-277` (`p521_fe_mul and p521_fe_sqr, whose magnitude and aliasing checks are VERIFY-only (no-op at L69)`) — FND-352735
- `p521/src/curves/secp521r1_field_mul.h:85-87` (`the one comment stating the magnitude-8 bound, in the generated 9x58 kernel`) — FND-352735
- `p521/UPSTREAM.md:34-53` (`the files adapted from upstream 813a75e and the upstream blob of field.h`) — FND-352735
- `p521/src/group.h:40-81` (`the 40 function declarations, none with a comment`) — FND-351033
- `p521/src/group_impl.h:690-747` (`p521_gej_impl_add_zinv_var and p521_gej_add_zinv_var, with no comment; VERIFY_CHECK(!b->infinity) of`) — FND-351033
- `p521/src/scalar.h:27-61` (`the 26 function declarations, 2 with a comment`) — FND-351033
- `p521/UPSTREAM.md:34-53` (`the files adapted from upstream 813a75e and the upstream blobs of group.h, group_impl.h and scalar.h`) — FND-351033

## Suggested fix for FND-352735

Copy upstream's comments into the port's field header, adjusted to P-521 where the text names secp256k1, starting
with the magnitude and aliasing rules of multiplication and squaring.

## Suggested fix for FND-351033

Copy upstream's comments into the port's headers, adjusted to P-521 where the text names secp256k1, starting with
the ones that state preconditions, and check each against the port's code where a function was rewritten, as add_ge was.
