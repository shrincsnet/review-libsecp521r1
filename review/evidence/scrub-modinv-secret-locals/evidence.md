# Recorded evidence — Zeroize remaining secret locals in modinv32/modinv64 constant-time inversion

Question: Should the constant-time modular inversion routines clear the sign masks, cond_negate and zeta locals that currently survive on the stack, as the README promises?

## FND-205414 — p521_modinv32_normalize_30 omits scrubbing of its volatile sign masks

- Severity: **low** · Reviews: 4
- Full record: [FND-205414](https://shrincs.review/findings/FND-205414/)

p521_modinv32_normalize_30 in p521/src/modinv32_impl.h declares secret-dependent volatile locals cond_add and vcond_negate (L63) and never clears them before return, scrubbing only v (L102). This leaves input-dependent stack residue, contradicting p521/README.md:74-75.

### What is happening

In p521_modinv32_normalize_30 (modinv32_impl.h, lines 59-105), the volatile locals cond_add and vcond_negate hold secret-dependent sign masks (lines 77, 80 and 90). Before returning, the function clears only the limb array v (line 102) and never writes zero to cond_add, vcond_negate or the non-volatile cond_negate (line 62).

### Why it matters

The masks are source-declared volatile, so the compiler must place them in stack memory. Their bits depend on the secret input being inverted, so partial sign information can remain readable after the call, weakening the documented scrubbing guarantee for secret field and scalar inversions.

## FND-180204 — p521_modinv64_normalize_62 leaves non-volatile cond_negate unscrubbed in its stack frame

- Severity: **low** · Reviews: 3
- Full record: [FND-180204](https://shrincs.review/findings/FND-180204/)

p521_modinv64_normalize_62's non-volatile cond_negate (L91, L115-116) is not cleared at L131. GCC 14.2 and Clang 19.1 at -O0 put it in its own 8-byte stack slot that survives the volatile-mask fix; at -O2/-O3 a plain cond_negate=0 is eliminated.

### What is happening

This is about libsecp521r1, not SHRINCS. cond_negate is a secret-dependent temporary distinct from the two volatile masks, and line 131 does not clear it. Built at -O0 with GCC 14.2.0 or Clang 19.1.7, both place cond_negate in its own eight-byte stack slot; zeroing only the volatile masks leaves that slot holding the sign mask after return. At -O2/-O3 both keep it in a register, and a plain zero assignment to non-volatile cond_negate is removed as a dead store; C guarantees neither clearing nor absence from memory.

### Why it matters

A build that spills the variable leaves an input-dependent sign bit on the stack after inversion, contrary to the stated scrubbing guarantee. The sign is one bit of a secret-derived value and can be read by a later stack disclosure; optimized builds on the tested compilers do not show this spill.

## FND-122391 — Constant-time SafeGCD omits input-dependent zeta from explicit clear blocks

- Severity: **low** · Reviews: 3
- Full record: [FND-122391](https://shrincs.review/findings/FND-122391/)

Both p521_modinv64 and p521_modinv32 in libsecp521r1 update an input-dependent local variable zeta during constant-time SafeGCD inversion, but omit zeta from their explicit zeroization blocks, contradicting p521/README.md's guarantee that all secret temporaries are wiped.

### What is happening

Both the 64-bit and 32-bit constant-time SafeGCD modular inversion functions maintain a local integer state variable called zeta whose value evolves at every step based on the parity of the secret input. While both functions explicitly wipe their multi-limb working arrays and transition matrices before returning, neither clear block wipes zeta. Because the final value of zeta varies with the secret input, input-dependent scalar state can remain on the stack or in registers after inversion completes.

### Why it matters

Leaving a secret-derived scalar unwiped violates the library's stated zeroization guarantee and weakens defense-in-depth against local memory or register inspection, even though recovering a full private key from zeta alone is not directly demonstrated.
