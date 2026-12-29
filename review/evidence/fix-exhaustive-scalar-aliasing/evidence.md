# Recorded evidence — Make exhaustive-order scalar helpers alias-safe and match production

Question: Should the small-order scalar helpers (inverse, half_gcd, set_b66_seckey) be alias-safe and have the same failure behavior as the production scalar implementation?

## FND-121100 — p521_scalar_inverse in scalar_low_impl.h clobbers aliased input *x via *r = 0

- Severity: **low** · Reviews: 2
- Full record: [FND-121100](https://shrincs.review/findings/FND-121100/)

Under EXHAUSTIVE_TEST_ORDER, p521_scalar_inverse (p521/src/scalar_low_impl.h:168-180, called by p521_scalar_inverse_var at L182-184) sets *r = 0 before reading *x, so r == x clobbers every nonzero scalar to 0 and vacuously passes VERIFY_CHECK at L178, diverging from aliasing-safe scalar_impl.h.

### What is happening

In the small-order exhaustive-test scalar backend, modular inversion writes zero into the output pointer before entering the search loop that reads the input pointer. Because the variable-time wrapper delegates directly to this same function, calling either inversion routine in place with the same input and output pointer immediately overwrites the input with zero. Every nonzero scalar therefore evaluates to zero instead of its modular inverse, and the trailing debug assertion that checks whether the input was zero or the output is nonzero passes silently because the input itself was zeroed.

### Why it matters

Production builds are unaffected because they compile the full-width backend, and current in-tree exhaustive tests pass distinct pointers. However, the bug breaks the shared scalar aliasing contract under exhaustive-test builds, silently corrupting any future in-place caller or test while defeating its own debug guard.

## FND-176264 — p521_scalar_half_gcd in scalar_low_impl.h clobbers aliased input *e via *v = 1

- Severity: **low** · Reviews: 3
- Full record: [FND-176264](https://shrincs.review/findings/FND-176264/)

Under EXHAUSTIVE_TEST_ORDER, p521_scalar_half_gcd (p521/src/scalar_low_impl.h:216-225) writes *v = 1 at L221 before reading *u = *e at L222, clobbering *e when v == e for all e in [2, order-1]; the other five binary/unary routines in scalar_low_impl.h are aliasing-safe.

### What is happening

In the low-order exhaustive-test backend (`p521/src/scalar_low_impl.h`), `p521_scalar_half_gcd` writes `*v = 1;` on line 221 before assigning `*u = *e;` on line 222. When `v == e`, line 221 overwrites `*e` with `1`, so line 222 sets `*u = 1` instead of the original scalar. For every `e >= 2`, returning `(u = 1, u_neg = 0, v = 1)` breaks `v * e == u (mod order)`.

### Why it matters

Production builds use the full-width backend and existing exhaustive tests pass distinct pointers, so there is no production runtime impact. Still, the test backend diverges from the production aliasing contract and silently produces wrong outputs whenever `v == e`.

## FND-143630 — The two secret-key parses differ on failure, and nothing in the tree reads the difference

- Severity: **informational** · Reviews: 4
- Full record: [FND-143630](https://shrincs.review/findings/FND-143630/)

Production moves zero into the output when the parse fails; the small-order twin leaves the reduced value. None of the twenty-one call sites reads the output on that path, and no small-order build calls the function at all. Both pieces of the one-line fix already exist in that file.

### What is happening

The divergence is real. Production computes validity and then conditionally moves zero into the
output, so a failed parse always leaves zero. The small-order twin computes the same validity and
returns, leaving whatever the reduction produced. They differ exactly when the failure came from
overflow with a non-zero residue; where the value is zero itself, both leave zero.

Nothing reads it. Across twenty-one call sites none touches the scalar after a false return, and the
failure assertions in the tests check only the returned integer. No small-order build calls the
function at all: the library call sites compile there, because the driver enables every module, but
none runs, because that driver calls no module entry point.

### Why it matters

Not today, and not in production. It matters because the two are meant to be substitutes.
