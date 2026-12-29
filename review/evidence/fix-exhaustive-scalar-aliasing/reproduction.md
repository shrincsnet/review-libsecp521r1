# Reproduction — Make exhaustive-order scalar helpers alias-safe and match production

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/scalar_low_impl.h`
- `p521/src/tests.c`

## Cited source locations

- `p521/src/scalar_low_impl.h:168-184` (`p521_scalar_inverse, p521_scalar_inverse_var`) — FND-121100
- `p521/src/scalar_impl.h:383-400` (`p521_scalar_inverse, p521_scalar_inverse_var (64-bit)`) — FND-121100
- `p521/src/scalar_impl.h:466-483` (`p521_scalar_inverse, p521_scalar_inverse_var (32-bit)`) — FND-121100
- `p521/src/scalar.h:39-40` (`p521_scalar_inverse, p521_scalar_inverse_var declarations`) — FND-121100
- `p521/src/scalar_low_impl.h:216-225` (`p521_scalar_half_gcd`) — FND-176264
- `p521/src/scalar_impl.h:747-881` (`p521_scalar_half_gcd`) — FND-176264
- `p521/src/scalar.h:51-58` (`p521_scalar_half_gcd, p521_scalar_split_g`) — FND-176264
- `p521/src/scalar_impl.h:226-233` (`the production parse and the conditional move that zeroes the output on failure`) — FND-143630
- `p521/src/scalar_low_impl.h:96-100` (`the small-order twin, which returns without clearing the output`) — FND-143630
- `p521/src/scalar_low_impl.h:196-200` (`the conditional move available in the same file, alongside the zero constant at its head`) — FND-143630
- `p521/src/tests.c:296-357` (`the three failure assertions, and the order-plus-one input built but never passed to this parse`) — FND-143630
- `p521/src/tests_exhaustive_order_impl.h:17-29` (`the small-order driver enabling every module, which is why the call sites compile but do not run`) — FND-143630

## Suggested fix for FND-121100

Read the input scalar into a local variable before clearing the output pointer, and use that local copy inside both the search loop and the trailing debug check.

## Suggested fix for FND-176264

Swap lines 221 and 222 in `p521/src/scalar_low_impl.h` (or save `const p521_scalar e_val = *e;` first) so `*u` reads `*e` before `*v = 1;` runs.

## Suggested fix for FND-143630

The production line, verbatim. The file already has both names it needs.
