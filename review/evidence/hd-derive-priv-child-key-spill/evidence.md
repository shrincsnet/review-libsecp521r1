# Recorded evidence — Prevent derived child key from spilling to uncleared stack in HD private derivation

Question: Should secp521r1_hd_derive_priv add compiler barriers and noinline on its secret-scalar helpers so the derived child_d cannot be spilled to stack slots outside the buffers that get cleared?

## FND-343870 — ARM Clang 18/22 and GCC 13 -O3 spill derived child_d outside cleared stack in secp521r1_hd_derive_priv

- Severity: **low** · Reviews: 3
- Full record: [FND-343870](https://shrincs.review/findings/FND-343870/)

In pure-release ARM Cortex-M0 and M3 -O3 builds (0 debug sections) under clang 18.1.3, clang 22.1.8, and arm-none-eabi-gcc 13.2.1, caller-frame CSE in secp521r1_hd_derive_priv spills 288-425 bits of derived child_d to unwiped stack slots below cleared buffers on normal depth 0..254 derivations.

### What is happening

This finding is about the libsecp521r1 C library, not the SHRINCS scheme. In pure-release ARM Cortex-M0 and Cortex-M3 -O3 builds under clang 18.1.3, clang 22.1.8, and arm-none-eabi-gcc 13.2.1, caller-frame common subexpression elimination between p521_scalar_is_zero and inlined p521_scalar_get_b66 spills 288 to 425 bits of derived child_d into anonymous stack slots below every cleared buffer, leaving them unwiped on return for every normal depth 0 to 254 derivation.

### Why it matters

Yes, as a secret-wiping failure on embedded ARM targets compiled with -O3. Up to 425 of the 521 bits of every newly derived child private key remain live on the stack after secp521r1_hd_derive_priv returns, contradicting the explicit memory-clearing guarantee in p521/README.md.
