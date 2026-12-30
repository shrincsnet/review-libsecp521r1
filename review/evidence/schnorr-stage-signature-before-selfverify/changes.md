# Changes and sources — Build signatures in a local buffer before self-verification in Schnorr sign and adaptor presign

Both functions write the 132-byte output into the caller buffer and then self-verify against msg and adaptor_point. If the output overlaps either input, the input is overwritten, self-verification fails, and the caller's data is wiped. Staging the signature locally keeps inputs intact until the check passes.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/schnorrsig/main_impl.h` | Stage the candidate signature in a local buffer, self-verify it there, copy to the caller only on success, and scrub the buffer on every path. | [FND-118577](https://shrincs.review/findings/FND-118577/) · [FND-154418](https://shrincs.review/findings/FND-154418/) |
| `p521/include/secp521r1_schnorrsig.h` | Document that the output may overlap msg or adaptor_point and what happens on failure. | [FND-118577](https://shrincs.review/findings/FND-118577/) · [FND-154418](https://shrincs.review/findings/FND-154418/) |
| `p521/src/test_verify.c` | Add a regression test where the signing output overlaps msg and adaptor_point, asserting results match non-overlapping calls. | [FND-118577](https://shrincs.review/findings/FND-118577/) · [FND-154418](https://shrincs.review/findings/FND-154418/) |