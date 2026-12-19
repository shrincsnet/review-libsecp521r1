# Changes and sources — Make pubkey and keypair tweak operations constant-time with respect to the tweak

secp521r1_ec_pubkey_tweak_mul branches on tweak66 overflow and zero before the constant-time multiply and is missing from ctime_tests.c. secp521r1_keypair_tweak_add accepts the static context and falls back to variable-time wNAF on a secret tweak. The PR removes the secret-dependent branches, requires a built generator context for the keypair tweak, and adds ctime coverage for both functions.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/p521_impl.h` | pubkey_tweak_mul now loads the pubkey first and masks overflowing or zero tweaks with cmov and memczero instead of branching on the tweak. | [FND-106429](https://shrincs.review/findings/FND-106429/) |
| `p521/src/eckey_impl.h` | Removed the early zero-tweak return; the caller now guarantees a nonzero scalar in constant time. | [FND-106429](https://shrincs.review/findings/FND-106429/) |
| `p521/src/modules/extrakeys/main_impl.h` | keypair_tweak_add now requires a built generator context and no longer has a variable-time fallback for the static context. | [FND-106428](https://shrincs.review/findings/FND-106428/) |
| `p521/include/secp521r1_extrakeys.h` | Documented that secp521r1_context_static is not allowed for keypair_tweak_add. | [FND-106428](https://shrincs.review/findings/FND-106428/) |
| `p521/src/ctime_tests.c` | Added a constant-time check for secp521r1_ec_pubkey_tweak_mul with a secret tweak, declassifying only the result. | [FND-106429](https://shrincs.review/findings/FND-106429/) |