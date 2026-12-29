# Recorded evidence — Clear secret limb temporaries in the 9x58 normalize and half routines

Question: Should the 9x58 normalize and half helpers wipe their secret limb temporaries with secp256k1_memclear_explicit, as the 21x25 versions do?

## FND-323503 — 9x58 field normalize and half omit memclear, leaving 64-84 B of secret limbs on Cortex-M0 GCC stacks

- Severity: **low** · Reviews: 2
- Full record: [FND-323503](https://shrincs.review/findings/FND-323503/)

Unlike field_21x25_impl.h, field_9x58_impl.h omits secp256k1_memclear_explicit in all five normalize and half routines. On Cortex-M0 GCC 13.2.1 (-O1/-O2/-O3/-Os), all five spill 64-84 B with zero clearing calls, and 72 B of normalizes_to_zero plus an 8 B half overhang survive p521_ecmult_gen.

### What is happening

This finding is about the libsecp521r1 C library, not the SHRINCS scheme. Because p521/src/field_9x58_impl.h omits secp256k1_memclear_explicit in all five helpers, ARM Cortex-M0 GCC builds (-O1, -O2, -O3, -Os) spill 64 to 84 bytes of secret field limbs onto the stack with zero clearing calls. Seventy-two bytes from tail p521_fe_impl_normalizes_to_zero and an 8-byte overhang from p521_fe_impl_half survive p521_gej_impl_add_ge and p521_ecmult_gen.

### Why it matters

Secret Jacobian coordinates remain in freed stack memory after p521_gej_impl_add_ge and p521_ecmult_gen return. Reading them requires a separate local stack-disclosure flaw, and deeper callers such as secp521r1_ec_pubkey_create later overwrite that depth during inversion.
