# Recorded evidence — Clear secret-derived field locals and masks on stack before returning

Question: Should p521_fe_equal, p521_gej_impl_add_ge_var and p521_modinv32_normalize_30 explicitly wipe their secret-derived locals before returning?

## FND-172515 — p521_fe_equal leaves secret-derived field difference na uncleared on stack

- Severity: **low** · Reviews: 3
- Full record: [FND-172515](https://shrincs.review/findings/FND-172515/)

In libsecp521r1@5576d1da, p521_fe_equal (field_impl.h:25-35) computes 4p - a + b in local p521_fe na and returns without p521_fe_clear(&na). secp521r1_adaptor_extract (L323) calls it on secret check_T and public T, leaving na unzeroed after check_T is cleared.

### What is happening

The shared constant-time field equality helper computes the unreduced difference between its operands in a local field-element structure, passes its address to the zero-normalization helper, and returns without wiping that local structure. During adaptor extraction, any build that materializes this temporary on the stack leaves the unreduced difference uncleared for at least one coordinate, or both if separate stack slots are allocated.

### Why it matters

On a mismatched adaptor point or scalar-overflow fallback, adaptor extraction zeroes its output and scrubs its points, yet a surviving stack difference still equals four times the prime minus a candidate coordinate plus the public coordinate. Combined with local memory disclosure and the public point, subtracting those limbs recovers the scrubbed coordinate bit-for-bit and can distinguish overflow rejections from point mismatches. Because this requires separate stack disclosure and depends on compiler optimization, it is a low-severity defense-in-depth deviation.

## FND-125790 — p521_gej_impl_add_ge_var leaves full secret-derived candidate point on stack in Silent Payments scan

- Severity: **low** · Reviews: 3
- Full record: [FND-125790](https://shrincs.review/findings/FND-125790/)

In libsecp521r1, p521_gej_impl_add_ge_var (group_impl.h L586-683, madd-2007-bl block L600-646) omits p521_fe_clear on its 11 locals, leaving u2 = unlabeled_output_ge.x and s2 = -unlabeled_output_ge.y (mod p) on stack during Silent Payments scanning.

### What is happening

This finding is about libsecp521r1, not the SHRINCS specification. During label scanning (`silentpayments/main_impl.h`, lines 662-664), `secp521r1_silentpayments_recipient_scan_outputs` sets `tx_output_gej` with `z = 1` and calls `p521_gej_add_ge_var` with `unlabeled_output_negated_ge` and `rzr = NULL`. Inside `p521_gej_impl_add_ge_var` (`group_impl.h`, lines 600-646), eleven local field elements (`z12` through `t2`) are never cleared before return, leaving `u2 = unlabeled_output_ge.x` and `s2 = -unlabeled_output_ge.y` (mod `p`) on the stack.

### Why it matters

A local reader of stale stack memory after return recovers both coordinates of the candidate output point `unlabeled_output_ge` directly from `u2` and `-s2`, without needing any transaction output. It does not reveal `scan_key66`, making this a defense-in-depth scrubbing gap.

## FND-131216 — 21x25 Schnorr signing reaches normalize_30 with uncleared volatile masks

- Severity: **low** · Reviews: 4
- Full record: [FND-131216](https://shrincs.review/findings/FND-131216/)

On 21x25 builds of libsecp521r1, Schnorr signing and adaptor presigning pass the nonce point's Z coordinate through field inversion into p521_modinv32_normalize_30, which leaves its volatile input-dependent sign masks cond_add and vcond_negate uncleared on the stack.

### What is happening

On 32-bit and 64-bit wide-multiply builds using the 21x25 field backend, both Schnorr signing and adaptor presigning convert the nonce-derived Jacobian point to affine coordinates by inverting its secret-dependent Z coordinate. That field inversion calls the 32-bit modular inverse routine, which invokes the normalization helper. Inside that helper, two source-declared volatile sign masks store input-dependent bits during normalization, yet the cleanup path only clears the output vector and leaves both volatile masks intact on the stack.

### Why it matters

Leaving secret-derived sign masks in volatile stack slots violates the library's stated guarantee of scrubbing secret temporaries. While exploitation requires local stack-memory disclosure, the residual bits leak sign information derived from the signing nonce.
