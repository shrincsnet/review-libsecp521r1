# Recorded evidence — Zero volatile sign-mask locals in p521_modinv64_normalize_62

Question: Should p521_modinv64_normalize_62 clear its secret-dependent cond_add and vcond_negate locals before returning?

## FND-125478 — p521_modinv64_normalize_62 leaves volatile sign masks uncleared on stack

- Severity: **low** · Reviews: 3
- Full record: [FND-125478](https://shrincs.review/findings/FND-125478/)

p521_modinv64_normalize_62 in p521/src/modinv64_impl.h declares secret-dependent volatile locals cond_add and vcond_negate (L92) and never clears them before return, scrubbing only t[9] (L131). This leaves input-dependent stack residue, contradicting p521/README.md:74-75.

### What is happening

In the modular inversion normalization routine, two local sign-mask variables are declared volatile so the compiler stores them in memory rather than keeping them only in registers. Both masks hold values that depend on the secret input being inverted. Before returning, the function explicitly wipes its temporary limb array but never writes zeros to either volatile mask variable. Because they are source-declared volatile locals, clearing them is straightforward in C rather than an unavoidable compiler limitation, yet their secret-dependent bits remain on the stack.

### Why it matters

Leaving input-dependent sign bits on the stack weakens defense-in-depth memory hygiene for secret-derived field inversions, such as elliptic curve coordinate conversions, allowing post-execution stack inspection or memory disclosure bugs to recover partial information about sensitive inputs.
