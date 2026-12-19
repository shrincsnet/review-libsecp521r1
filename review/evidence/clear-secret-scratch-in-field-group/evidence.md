# Recorded evidence — Clear secret-dependent scratch variables in field and group helpers

Question: Should the field, modinv and group helpers explicitly clear their secret-dependent local temporaries before returning, as README lines 74-75 promise?

## FND-115480 — Uncleared secret-dependent zeta state in p521_modinv32

- Severity: **low** · Reviews: 2
- Full record: [FND-115480](https://shrincs.review/findings/FND-115480/)

p521_modinv32 in p521/src/modinv32_impl.h omits zeta from its explicit clearing block (L432-436) despite zeta evolving from secret-dependent g parity during divsteps. Distinct secret inputs yield distinct final zeta values, violating p521/README.md L74-75.

### What is happening

The untouched tracking variable is not a harmless public loop counter. During each division step, its value is conditionally negated based on the lowest bit of a working value initialized from the secret input. As a result, its final value after all iterations depends directly on the secret scalar or field element being inverted. Different secret inputs produce different final values, yet the cleanup block skips clearing this variable.

### Why it matters

Leaving secret-derived state uncleaned weakens defense-in-depth against memory disclosure, core dumps, or stack reuse. While a single final value leaks only partial information and compiler register allocation may vary, it breaks the library's documented zeroization guarantee.

## FND-108872 — 21x25 p521_fe_mul_inner and p521_fe_sqr_inner leave the result in an uncleared local array t

- Severity: **low** · Reviews: 2
- Full record: [FND-108872](https://shrincs.review/findings/FND-108872/)

In rbitcoin-org/libsecp521r1 the 21x25 p521_fe_mul_inner and p521_fe_sqr_inner build the whole result in a local array t and never clear it, unlike five sibling functions. After a caller clears its result, 20 or 21 of the 21 limbs are still on the stack (compiled and run, gcc and clang).

### What is happening

This is not about SHRINCS; it is about the P-521 library libsecp521r1. In `p521/src/curves/secp521r1_field_mul.h`, lines 6-36 and 38-83, the 21x25 `p521_fe_mul_inner` and `p521_fe_sqr_inner` build the whole result in a local array `t` (lines 9 and 41), copy it to `r` and return without clearing `t`. A caller that clears its result afterwards still leaves a copy: in a compiled test, 20 or 21 of the 21 limbs were still on the stack.

### Why it matters

Only as defence in depth. Reading the copy needs a separate way to read stack memory that is no longer in use. Which value is left when a public function returns depends on the compiler. With gcc 14.2 at `-O2` it was only the y coordinate of the public key. With clang 19.1.7 at `-O2`, after `secp521r1_context_randomize`, it was the y coordinate of the new `ge_offset`, which that function clears from its own locals.

## FND-117120 — 9x58 p521_fe_mul_inner and p521_fe_sqr_inner leave t0..t8 uncleared on the stack

- Severity: **low** · Reviews: 3
- Full record: [FND-117120](https://shrincs.review/findings/FND-117120/)

In rbitcoin-org/libsecp521r1 (5576d1da), 9x58 p521_fe_mul_inner/sqr_inner hold the result in local uint64_t t0..t8 and return without secp256k1_memclear_explicit, though README L74-75 promises scrubbing. Zeroed-stack gcc -O0 leaves all nine limbs; gcc -Os struct leaves six (mul), four (sqr).

### What is happening

This is not about SHRINCS; it is about libsecp521r1. In the default 9x58 field, `p521_fe_mul_inner` and `p521_fe_sqr_inner` in `p521/src/curves/secp521r1_field_mul.h` hold the result in local `uint64_t t0..t8`, copy them to `r`, and return without clearing them. Callers that clear their own field variables leave those callee stack slots behind; on a zeroed stack at gcc -O0 all nine limbs remain, and gcc -Os with the struct 128-bit path leaves six from multiplication and four from squaring.

### Why it matters

Only as defence in depth. Reading old stack memory needs a separate disclosure capability, and no key is recovered here. It is above informational because the library promises the wipe, sibling field code clears temporaries, and clearing caller copies cannot remove the callee copy.

## FND-116110 — p521_ge_impl_set_all_gej_var leaves secret-derived Z-inverse u on stack during Silent Payments scanning

- Severity: **low** · Reviews: 2
- Full record: [FND-116110](https://shrincs.review/findings/FND-116110/)

In libsecp521r1, p521_ge_impl_set_all_gej_var (group_impl.h L190-227) omits p521_fe_clear(&u) unlike set_all_gej (L172), even though Silent Payments scanning (silentpayments/main_impl.h L475) calls it on secret-derived label_candidates_gej and explicitly clears all sibling intermediates.

### What is happening

`p521_ge_impl_set_all_gej_var` is not limited to public tables. `p521_sp_check_label_batch` (`silentpayments/main_impl.h`, line 475) passes secret-derived `label_candidates_gej` points to it during recipient scanning, leaving `u = label_candidates_gej[first_i].z^-1` uncleared on the stack after return.

### Why it matters

During scanning, `p521_gej_add_ge_var` (`group_impl.h`, lines 600-645) sets each candidate's `z` coordinate to `2 * (unlabeled_output.x - tx_output.x) mod p`. From public on-chain `tx_output.x` and the dead stack value `u`, an attacker with stack read recovers `unlabeled_output.x = tx_output.x + (2 * u)^-1 mod p`, defeating the module's explicit stack clearing.

## FND-115127 — Uncleared secret-derived curve-point scratch in derive_priv callees

- Severity: **low** · Reviews: 3
- Full record: [FND-115127](https://shrincs.review/findings/FND-115127/)

secp521r1_hd_derive_priv passes the parent secret scalar to p521_ecmult_gen, which calls p521_gej_add_ge, p521_gej_double, and p521_gej_rescale. Those helpers return without clearing address-taken p521_fe locals, leaving secret-derived values on the stack.

### What is happening

While the fixed-length public key parsing check is accurate, the claim that all secret scratch memory is cleared is false. The previous review only inspected local variables inside the top-level key derivation function and ignored the helper functions it calls. During scalar multiplication with the parent secret key, the elliptic curve addition, doubling, and rescaling helpers allocate temporary field-element variables holding secret-derived curve coordinates and blinding values, then return without zeroing them.

### Why it matters

Leaving secret-derived intermediate curve coordinates and blinding values in uncleared stack frames weakens defense in depth. If memory is later disclosed via a crash dump, cold boot, or uninitialized stack read, remnants of the parent private key calculation could be exposed.
