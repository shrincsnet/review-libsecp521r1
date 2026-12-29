# Recorded evidence — Use constant-time multiplication and inversion for secret tweaks in Silent Payments and keypair tweaking

Question: Should Silent Payments sender code and keypair_tweak_add compute secret-tweak points and convert them to affine form with constant-time routines instead of the variable-time inversion?

## FND-119191 — Silent Payments routes secret-derived t_k and Z coordinates through p521_fe_impl_inv_var

- Severity: **low** · Reviews: 3
- Full record: [FND-119191](https://shrincs.review/findings/FND-119191/)

Silent Payments declassifies secret output tweak t_k and calls p521_eckey_pubkey_tweak_add and p521_ge_set_all_gej_var, reaching variable-time p521_fe_impl_inv_var without stack memclear on secret-derived coordinates.

### What is happening

In Silent Payments (`silentpayments/main_impl.h`), secret-derived output tweaks `t_k` and label candidates reach `p521_fe_impl_inv_var` along two paths. First, `p521_sp_create_output_tweak` (line 105) declassifies `t_k` so `p521_eckey_pubkey_tweak_add` (lines 125, 627) can run variable-time `p521_ecmult` and `p521_ge_set_gej_var`, which calls `p521_fe_impl_inv_var`. Second, `p521_sp_check_label_batch` (line 475) passes secret-derived `label_candidates_gej` to `p521_ge_set_all_gej_var`, which also calls `p521_fe_impl_inv_var`.

### Why it matters

The tweak `t_k` is secret wallet material (added to the spend key and kept private to prevent transaction linkage) that Silent Payments explicitly clears afterwards. Calling `p521_fe_impl_inv_var` exposes secret-derived Jacobian coordinates to variable-time timing and leaves unzeroed copies on the stack.

## FND-140960 — Secret-tweak paths reach variable-time divsteps_30_var on 21x25 builds

- Severity: **informational** · Reviews: 3
- Full record: [FND-140960](https://shrincs.review/findings/FND-140960/)

On libsecp521r1 21x25 builds, p521_modinv32_divsteps_30_var is not isolated from secrets: keypair_tweak_add's static-context fallback and the Silent Payments sender t_k path both feed secret-tweak-dependent Jacobian Z coordinates into variable-time inversion.

### What is happening

On 21x25 builds, variable-time field inversion calls the 32-bit variable-time modular inverse loop, which invokes the variable-time divsteps routine. Two secret-dependent paths reach this chain: the keypair tweak fallback when using the static context, and the Silent Payments output public key derivation using a secret-derived tweak. Both pass a secret-tweak-dependent Jacobian Z coordinate into variable-time inversion, refuting the claim that the tweak helper only processes public data.

### Why it matters

Yes. Feeding secret-tweak-dependent coordinates into variable-time inversion leaks timing information about secret tweaks on 21x25 builds, undermining constant-time guarantees for keypair tweaking and Silent Payments sender operations.
