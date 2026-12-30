# Changes and sources — Test keypair_tweak_add with zero, out-of-range and negating tweaks

No test passes a zero tweak, a tweak >= n, or a tweak equal to -sk to keypair_tweak_add. No test checks that the keypair is zeroed on failure. Extend test_negative_and_boundary_apis to cover these.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds a test covering zero, n and -sk tweaks for secp521r1_keypair_tweak_add, including checking the keypair is zeroed on failure. | [FND-119909](https://shrincs.review/findings/FND-119909/) |