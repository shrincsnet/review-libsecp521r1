# Recorded evidence — Make pubkey and keypair tweak operations constant-time with respect to the tweak

Question: Should secp521r1_ec_pubkey_tweak_mul and secp521r1_keypair_tweak_add avoid secret-dependent branches and variable-time arithmetic on tweak66, and be covered by ctime tests?

## FND-106429 — secp521r1_ec_pubkey_tweak_mul branches on secret tweak66 before p521_ecmult_const and skips ctime_tests

- Severity: **low** · Reviews: 3
- Full record: [FND-106429](https://shrincs.review/findings/FND-106429/)

In rbitcoin-org/libsecp521r1, p521_eckey_pubkey_tweak_mul uses constant-time p521_ecmult_const, yet secp521r1_ec_pubkey_tweak_mul branches early on tweak66 overflow and zero without declassification, bypasses pubkey_load on overflow, and is omitted from ctime_tests.c.

### What is happening

This is not about SHRINCS. Although `libsecp521r1` replaced upstream variable-time multiplication with constant-time `p521_ecmult_const`, it left two unguarded early branches on secret `tweak66` (`!overflow` at `p521_impl.h` line 738 and `p521_scalar_is_zero(tweak)` at `eckey_impl.h` line 132) and omitted `secp521r1_ec_pubkey_tweak_mul` from `p521/src/ctime_tests.c`. Line 738 also short-circuits `secp521r1_pubkey_load` when `tweak66 >= n`, suppressing `illegal_callback` on invalid public keys.

### Why it matters

Yes, as a defense-in-depth and API-consistency defect. Under Valgrind taint checking, a secret `tweak66` fails immediately on both branches, and timing separates `tweak66 >= n`, `tweak66 == 0`, and valid tweaks. Custom `illegal_callback` handlers also miss invalid public keys when `tweak66 >= n`, unlike `secp521r1_ec_pubkey_tweak_add` (line 701).

## FND-106428 — secp521r1_keypair_tweak_add runs variable-time wNAF on secret tweak66 under secp521r1_context_static

- Severity: **medium** · Reviews: 3
- Full record: [FND-106428](https://shrincs.review/findings/FND-106428/)

In rbitcoin-org/libsecp521r1, secp521r1_keypair_tweak_add treats tweak66 as secret on dynamic contexts, yet accepts secp521r1_context_static without error and silently runs variable-time Strauss wNAF and variable-time field inversion on tweak66 in its fallback branch, untested by ctime_tests.c.

### What is happening

This is not about SHRINCS. In `rbitcoin-org/libsecp521r1`, `secp521r1_keypair_tweak_add` omits the built-context check enforced by `secp521r1_keypair_create` (line 49) and `p521/include/secp521r1_extrakeys.h` (lines 35-40) does not forbid `secp521r1_context_static`. Passing `secp521r1_context_static` succeeds while silently taking the fallback branch, which branches on `ret` and runs variable-time Strauss wNAF (`p521_ecmult_wnaf_g`) and variable-time field inversion (`p521_fe_inv_var`) on `tweak66`.

### Why it matters

Yes. Callers using `secp521r1_context_static` with secret tweaks (such as hardened HD or Silent Payments tweaks) lose constant-time protection without error, exposing `tweak66` via branch timing and `p521_pre_g` cache accesses. Because `ctime_tests.c` (line 544) only tests a dynamic context, Valgrind never catches this path.
