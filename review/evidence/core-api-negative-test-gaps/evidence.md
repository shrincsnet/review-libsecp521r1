# Recorded evidence — Close negative-test gaps in tweak, recovery, keypair and MuSig2 tests

Question: Should the core test suite cover tweak >= n for multiplicative tweaks, overflowing recoverable-signature parses, a mismatched MuSig2 secnonce, and a keypair_sec NULL check that can actually fail?

## FND-115972 — No test passes a tweak at or above n to secp521r1_ec_seckey_tweak_mul or secp521r1_ec_pubkey_tweak_mul

- Severity: **informational** · Reviews: 3
- Full record: [FND-115972](https://shrincs.review/findings/FND-115972/)

In rbitcoin-org/libsecp521r1 the negative-boundary block of p521/src/test_verify.c announces a tweak >= n check, but out-of-range tweaks reach only the additive tweak APIs; the two multiplicative tweak APIs, which carry their own overflow rejection, are tested with a zero tweak only.

### What is happening

This is not about SHRINCS. In `rbitcoin-org/libsecp521r1`, the "tweak >= n" case the comment announces is applied only to `secp521r1_ec_seckey_tweak_add` and `secp521r1_ec_pubkey_tweak_add`, at lines 831-832. The two multiplicative calls, at lines 826-827, receive only the all-zero tweak. No other test in the repository supplies a tweak at or above n to `secp521r1_ec_seckey_tweak_mul` or `secp521r1_ec_pubkey_tweak_mul`.

### Why it matters

Both functions reject such a tweak today, each through its own overflow flag in `p521/src/p521_impl.h`, so there is no security consequence now. The coverage still matters, because that rejection is written twice and not shared with the additive helper the suite does test: were either copy dropped, the caller's tweak would be reduced modulo n in silence, and the suite would still pass, while the same mistake in the additive functions fails at line 831.

## FND-124509 — Recoverable-signature compact parser's overflow rejection and zero fill are not exercised by any test

- Severity: **informational** · Reviews: 3
- Full record: [FND-124509](https://shrincs.review/findings/FND-124509/)

libsecp521r1's P-521 test suite never calls the recoverable-signature compact parser with r or s at or above the group order, so the overflow rejection and the zero fill of the output struct are unpinned by tests, unlike the upstream libsecp256k1 recovery test it was ported from.

### What is happening

No test in the P-521 tree calls this parser with `r` or `s` at or above the group order. The only P-521 call sites are `test_verify.c:712` (valid input, asserts `== 1`), `test_verify.c:770` (`recid = 4`, asserts `== 0` and the callback count) and `fuzz_p521.c:141` (branches on the result, asserts nothing). The upstream libsecp256k1 negative test in `src/modules/recovery/tests_impl.h:89-95` was not carried over, and `p521/src/modules/recovery/` has no `tests_impl.h`.

### Why it matters

The overflow rejection and zero fill keep an out-of-range compact signature from being stored and later converted or recovered. The code is correct by inspection, but nothing in the suite would fail if a future edit dropped the `ret &= !overflow` lines or the `memset`. The fuzz harness reaches the rejection only by chance and checks neither the return value nor the struct.

## FND-113317 — test_verify.c keypair_sec NULL-keypair check cannot fail: an earlier ec_pubkey_serialize call zeroed out66

- Severity: **informational** · Reviews: 3
- Full record: [FND-113317](https://shrincs.review/findings/FND-113317/)

In libsecp521r1 test_verify.c, out66 is filled with 0x55 at line 764, but secp521r1_ec_pubkey_serialize clears it at line 766 before it rejects the zeroed key. The check at line 774 that keypair_sec with a NULL keypair cleared out66 therefore compares zeros with zeros and cannot fail.

### What is happening

This finding is about the libsecp521r1 test suite, not about SHRINCS itself. Line 766 calls secp521r1_ec_pubkey_serialize with out66 as output and a zeroed public key. That function clears the full output buffer (p521/src/p521_impl.h, line 318) and only then rejects the key. Lines 768 and 770 do not write out66. So out66 is already all zero when line 772 runs, and the comparison at line 774 is true whether or not secp521r1_keypair_sec clears seckey66.

### Why it matters

The library code is correct today: secp521r1_keypair_sec clears seckey66 at line 67 of the extrakeys module, before the NULL-keypair check. Only the test is weak. If someone removed that clear or moved it below the check, the suite would still pass, and a caller whose illegal-argument callback returns would keep old bytes in its seckey66 buffer. Keys, signatures and verification are not affected.

## FND-125964 — All four disjuncts of the partial_sign consistency guard are false in all 29 pinned calls

- Severity: **informational** · Reviews: 1
- Full record: [FND-125964](https://shrincs.review/findings/FND-125964/)

The task asks whether any test pairs a MuSig2 secnonce with a keypair it was not generated for. None does: all 29 pinned calls pair them. The guard that would catch it is a four-way condition, and the other three disjuncts are never true either, so the whole branch is unreached.

### What is happening

This is about libsecp521r1, not about SHRINCS. The assertion holds. The suite calls the function 29
times and every call pairs a secret nonce with a keypair built from the same secret key, so the
comparison never fails. The three other reasons the same condition can fire are untested too: every
keypair is made by the library's own constructor, and the only struct bytes any test alters before
a call are two cache fields, both well-formed and both loading without complaint.

### Why it matters

As a measurement, not a defect. The check is the one thing standing between a signer and a partial
signature produced with a nonce bound to another key, and deleting it would not fail the suite. The
13 negative calls that do exist all vary the session or the cache, so they exercise the binding
checks that follow this guard rather than the guard itself.
