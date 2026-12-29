# Reproduction — Add missing VERIFY and checkmem guards to scalar helpers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_impl.h`

## Cited source locations

- `p521/src/scalar_impl.h:555-566` (`p521_scalar_cmov omits checkmem and trailing scalar verify`) — FND-180310
- `p521/src/scalar_low_impl.h:198-208` (`exhaustive scalar cmov includes both checks`) — FND-180310
- `p521/src/field_9x58_impl.h:339-349` (`field_9x58 cmov destination check at L343`) — FND-180310
- `p521/src/field_21x25_impl.h:262-272` (`field_21x25 cmov destination check at L266`) — FND-180310
- `src/checkmem.h:111-115` (`CHECKMEM_CHECK_VERIFY only active under VERIFY plus memory checker`) — FND-180310
- `p521/src/ecmult_gen_impl.h:149-157` (`paired field f and scalar b cmov destinations in gen_blind`) — FND-180310
- `p521/src/scalar.h:17` — FND-220168
- `p521/src/scalar.h:60-65` — FND-220168
- `p521/src/scalar_impl.h:83-87` — FND-220168
- `p521/src/scalar_impl.h:252-267` — FND-220168
- `p521/src/scalar_impl.h:269-286` — FND-220168
- `p521/src/scalar_impl.h:288-332` — FND-220168
- `p521/src/scalar_impl.h:334-346` — FND-220168
- `p521/src/scalar_impl.h:354-366` — FND-220168
- `p521/src/scalar_impl.h:368-381` — FND-220168
- `p521/src/scalar_impl.h:383-400` — FND-220168
- `p521/src/scalar_impl.h:407-435` — FND-220168
- `p521/src/scalar_impl.h:437-464` — FND-220168
- `p521/src/scalar_impl.h:466-483` — FND-220168
- `p521/src/scalar_impl.h:568-612` — FND-220168
- `p521/src/tests.c:266-292` — FND-220168
- `p521/src/tests.c:367-380` — FND-220168
- `src/util.h:167-172` — FND-220168

## Suggested fix for FND-180310

Add the destination definedness check and trailing scalar verification to p521_scalar_cmov, matching the field and exhaustive scalar implementations, and keep the check disabled outside VERIFY plus a memory checker as the shared macro already does.

## Suggested fix for FND-220168

Add P521_SCALAR_VERIFY on the scalar input of the to_signed helpers and on the scalar output of the from_signed helpers, matching the sibling scalar helpers.
