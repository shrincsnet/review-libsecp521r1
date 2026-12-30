# Changes and sources — Make CI build the p521 configurations it claims to cover

The INT64 precompute branch is never compiled, order 61 never runs with USE_FORCE_WIDEMUL_INT128_STRUCT, and the matrix window and comb settings never reach the p521 build. Update the CI scripts so these configurations are built and tested.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/ci/check_repro.sh` | Regenerate and diff the precomputed tables under both the default and forced INT64 backends so the 32-bit print path is exercised. | [FND-119017](https://shrincs.review/findings/FND-119017/) |
| `p521/ci/ci.sh` | Build and run the order-61 exhaustive test when the struct 128-bit kernel is selected, so window 5 is covered with that backend. | [FND-181701](https://shrincs.review/findings/FND-181701/) |