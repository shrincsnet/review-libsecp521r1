# Reproduction — Add field test guarding the top-limb term of 21x25 normalize

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/tests.c`

## Cited source locations

- `p521/src/field_21x25_impl.h:41-68` (`p521_fe_impl_normalize, the p test at L56`) — FND-349006
- `p521/src/tests.c:44-162` (`run_field_tests`) — FND-349006
- `p521/src/field_9x58_impl.h:43-82` (`p521_fe_impl_normalize, the 9x58 twin at L64, whose top-limb term the tests do catch`) — FND-349006

## Suggested fix for FND-349006

A deterministic case in run_field_tests: read 2^500 - 1, 2^520 + 2^500 - 1 and 2^521 - 1 - 2^500 with p521_fe_set_bytes_limit, normalize each with normalize and normalize_var, and require get_bytes to return the same bytes. evidence/fixcheck.c does this: the pinned file passes, and the mutant stops at the VERIFY_CHECK of line 63.
