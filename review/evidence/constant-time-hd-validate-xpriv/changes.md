# Changes and sources — Make p521_hd_validate_xpriv branchless on secret input

The function compares the header and depth bytes with variable-time memcmp and returns early on opaque secret input. This differs from keypair_load and escapes the constant-time tests. The fix is to accumulate mismatches branchlessly and always parse the key.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/hd/main_impl.h` | Replace short-circuit memcmp and early returns in xpriv validation with branchless accumulation, always parse the scalar, and zero it on failure. | [FND-107982](https://shrincs.review/findings/FND-107982/) |
| `p521/src/ctime_tests.c` | Cover tainted xpriv and serialized input through serialize, seckey, xpub_from_xpriv and parse, including invalid-header and bad-fingerprint rejection. | [FND-107982](https://shrincs.review/findings/FND-107982/) |