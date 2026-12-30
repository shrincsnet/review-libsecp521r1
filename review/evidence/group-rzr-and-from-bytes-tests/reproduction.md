# Reproduction — Test rzr handling and p521_ge_from_bytes failure behaviour in group tests

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/group.h`
- `p521/src/tests.c`

## Cited source locations

- `p521/src/tests.c:574-643` (`run_group_tests (L597-604 P+Q rzr check, L598 add_var NULL, L622-627 P+P rzr write/check, L632-637 P`) — FND-249651
- `p521/src/group_impl.h:506-688` (`p521_gej_double_var, p521_gej_add_var (L537, L552, L554, L562), p521_gej_add_ge_var (L595, L657, L65`) — FND-249651
- `p521/src/group.h:63-66` (`p521_gej_double_var, p521_gej_add_var, p521_gej_add_ge_var bare declarations omitting rzr contract`) — FND-249651
- `p521/src/ecmult_impl.h:43-80` (`p521_ecmult_odd_multiples_table (L76 sole production non-NULL rzr consumer, no ai.infinity check, sa`) — FND-249651
- `p521/src/tests.c:506-520` (`run_group_tests p521_ge_from_bytes(_ext) test block`) — FND-256332
- `p521/src/tests.c:554-557` (`run_group_tests unconditional overwrite of p1`) — FND-256332
- `p521/src/group_impl.h:875-912` (`p521_ge_from_bytes and p521_ge_from_bytes_ext`) — FND-256332
- `p521/src/group_impl.h:369-377` (`p521_ge_set_infinity`) — FND-256332
- `p521/src/field_impl.h:176-187` (`p521_fe_set_bytes_limit`) — FND-256332
- `p521/src/field_9x58_impl.h:262-272` (`p521_fe_impl_set_bytes_limit (9x58)`) — FND-256332
- `p521/src/field_21x25_impl.h:191-198` (`p521_fe_impl_set_bytes_limit (21x25)`) — FND-256332

## Suggested fix for FND-249651

Assert `p521_fe_normalizes_to_zero(&rzr)` after `tests.c` line 635, test `p521_gej_add_var` with non-`NULL` `rzr` across all valid branches (plus `b->infinity` on `add_ge_var`), and document the `rzr` contract in `p521/src/group.h`.

## Suggested fix for FND-256332

Before each negative call in `p521/src/tests.c` lines 515-520, set `p1 = p0`, assert `p1.infinity == 1`, `p521_fe_is_zero(&p1.x)`, `p521_fe_is_zero(&p1.y)`, and `P521_GE_VERIFY(&p1)`, and add `y = p` and `y >= 2^521` cases.
