# Changes and sources — Check the packed-serializer result for the nonce point in schnorrsig_sign

Sign ignores the serializer's failure for an infinite R and leaves r_enc uninitialised. Self-verify accepts only if those bytes happen to encode k*G, so rejection is not guaranteed. Mirror the presign check and zero the output on failure.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/schnorrsig/main_impl.h` | Fail signing when the nonce point is infinity (as adaptor presign does) so the failure path zeroes the output without reading uninitialised r_enc bytes, and zero-initialise r_enc. | [FND-288849](https://shrincs.review/findings/FND-288849/) |