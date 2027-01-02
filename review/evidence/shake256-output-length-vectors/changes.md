# Changes and sources — Add SHAKE256 known-answer vectors for 16, 32 and 64-byte outputs

The current vectors only cover 66, 130 and 132-byte outputs, so the 8-byte out_len domain separation is not pinned for other lengths. Adding known-answer rows makes any drift between declared and squeezed length fail CI.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds a test that pins the SHAKE256 v4 declared-length framing at 16, 32 and 64 bytes (determinism and length binding), run from the existing test flow. | [FND-387660](https://shrincs.review/findings/FND-387660/) |