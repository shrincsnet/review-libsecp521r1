# Recorded evidence — Load and validate pubkeys before early-returning on bad tweak or signature

Question: Should tweak_mul, schnorrsig_verify and adaptor_preverify always call pubkey_load (and fire illegal_callback) before returning early on an overflowing tweak or malformed signature?

## FND-394003 — tweak_mul, schnorrsig_verify, and adaptor_preverify short-circuit pubkey_load, suppressing illegal_callback

- Severity: **low** · Reviews: 3
- Full record: [FND-394003](https://shrincs.review/findings/FND-394003/)

At libsecp521r1 5576d1da, tweak_mul (p521_impl.h L738) short-circuits pubkey_load on tweak overflow while wiping pubkey, and schnorrsig_verify/adaptor_preverify (L109-118, L224-234) return 0 on untrusted signatures before validating pubkey or adaptor_point.

### What is happening

This finding is about libsecp521r1 public-key argument validation rather than SHRINCS itself. Three public API functions short-circuit `secp521r1_pubkey_load` behind untrusted or runtime-failing inputs. In `secp521r1_ec_pubkey_tweak_mul` (line 738), a tweak value at or above the curve order short-circuits the `&&` expression, skipping public-key validation while still zeroing the public key buffer at line 739. In `secp521r1_schnorrsig_verify` (lines 109-118) and `secp521r1_adaptor_preverify` (lines 224-234), malformed untrusted signature bytes return zero before validating the caller's public key or adaptor point, and line 231 uses `||` to short-circuit adaptor-point validation when the public key is invalid.

### Why it matters

Caller bugs that pass corrupted or uninitialized public key structs silently go undetected whenever a tweak overflows or an untrusted signature fails parsing, inconsistent with sibling functions in the same library.

## FND-394953 — Pubkey tweak_mul skips illegal callback for a bad pubkey when tweak overflows

- Severity: **low** · Reviews: 2
- Full record: [FND-394953](https://shrincs.review/findings/FND-394953/)

Yes: with an invalid or all-zero secp521r1_pubkey and tweak66 >= n (or top 7 bits set), secp521r1_ec_pubkey_tweak_mul returns 0, zeroes the pubkey, and never calls illegal_callback, while tweak_add calls it. No header comment or test specifies this order.

### What is happening

This finding is about the external P-521 library
`rbitcoin-org/libsecp521r1`, not SHRINCS itself. Yes, the skip happens:
`tweak_mul` (`p521/src/p521_impl.h`, lines 737 to 739) parses the tweak
first and only loads the pubkey when the tweak does not overflow, so an
invalid or all-zero pubkey with an overflowing tweak returns 0 with no
illegal callback. `tweak_add` (lines 701 to 703) loads the pubkey first,
so the same input does invoke the callback. No header comment or test
specifies this order.

### Why it matters

Only at the edges. Both functions return 0 and zero the pubkey, so no
invalid point is accepted. But a caller using the callback to detect a
corrupted pubkey sees an abort from one function and a silent failure
from the other for the same doubly-invalid input.
