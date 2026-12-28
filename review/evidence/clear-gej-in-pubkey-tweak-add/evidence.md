# Recorded evidence — Clear the secret-derived Jacobian point in p521_eckey_pubkey_tweak_add

Question: Should p521_eckey_pubkey_tweak_add wipe its stack-local p521_gej before returning, as p521_eckey_pubkey_tweak_mul already does?

## FND-139320 — p521_eckey_pubkey_tweak_add leaves secret-derived Jacobian pt uncleared

- Severity: **low** · Reviews: 2
- Full record: [FND-139320](https://shrincs.review/findings/FND-139320/)

p521_eckey_pubkey_tweak_add (eckey_impl.h:111-122) passes stack-local p521_gej pt and a secret tweak to p521_ecmult (ecmult_impl.h:235), then returns without p521_gej_clear(&pt), unlike tweak_mul (eckey_impl.h:137), leaving secret-derived coordinates on the stack.

### What is happening

The public-key additive tweak helper allocates a stack-local Jacobian point, passes it to the general point-multiplication routine with a secret tweak scalar, converts the result to affine coordinates, and returns without clearing the local point. Unlike the sibling multiplicative tweak helper, which explicitly clears its Jacobian point before returning, this additive path leaves secret-derived coordinates on the stack. Secret tweaks from silent payments, hierarchical deterministic derivation, and keypair fallback paths all reach this routine.

### Why it matters

Leaving secret-derived intermediate Jacobian coordinates on the stack weakens defense-in-depth memory hygiene. If a later memory disclosure or uninitialized-stack read occurs, residual stack data from secret tweak computations could be exposed.
