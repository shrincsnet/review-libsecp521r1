# Changes and sources — Clarify s = 0 in the P-521 Schnorr BIP and add an (r, n-s) negative vector

The BIP lists s = 0 as invalid while the verification step only rejects s >= n, and the public header omits the scalar range. No test vector rejects a signature whose s is replaced by n - s, so a verifier accepting both forms passes all 23 rows. This PR adds the spec note and one generated negative row.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/include/secp521r1_schnorrsig.h` | Document the accepted scalar range 0 <= s < n, that s = 0 is accepted only if the equation holds, and that (r, n - s) is rejected. | [FND-191758](https://shrincs.review/findings/FND-191758/) |
| `p521/src/test_verify.c` | Add a negative test that replaces s with n - s in a known-good signature and checks verification fails. | [FND-333997](https://shrincs.review/findings/FND-333997/) |