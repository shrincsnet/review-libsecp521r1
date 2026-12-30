# Changes and sources — Add CI lanes that compile the INT128_STRUCT field kernel with frame limits and sanitizers

The -Wframe-larger-than gate covers only the native-int128 and INT64 lanes, so the INT128_STRUCT lane, which has the larger frames, is never gated. No sanitizer job forces WIDEMUL=int128_struct, so that kernel branch is never sanitized, and MSan misses the 21x25 backend. The PR adds the missing matrix rows and scripts.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/ci/ci.sh` | Adds an opt-in frame-size check that follows WIDEMUL and CFLAGS, so CI can gate the INT128_STRUCT kernel at P521_WINDOW_A=4 or 2, with or without sanitizers. | [FND-184003](https://shrincs.review/findings/FND-184003/) · [FND-173362](https://shrincs.review/findings/FND-173362/) |