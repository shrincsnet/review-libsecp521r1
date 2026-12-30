# Changes and sources — Fix public header comments for HD, tagged SHAKE, selftest and Windows linking

Several header comments do not match the code. secp521r1_hd_xpriv_seckey claims a chaincode output it lacks. secp521r1_tagged_shake256 does not say that the tag is exactly taglen bytes. The selftest-before-static-context requirement is undocumented. SECP521R1_STATIC is needed on Windows but never mentioned.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/include/secp521r1_hd.h` | The xpriv_seckey comment promised a chaincode output the function does not have; it now says it extracts only the secret key and points to the 146-byte serializer (bytes 16..79) for the chaincode. | [FND-158262](https://shrincs.review/findings/FND-158262/) |
| `p521/include/secp521r1.h` | Documented the exact tag/msg byte-count rule and the C string literal terminator pitfall for secp521r1_tagged_shake256. | [FND-251864](https://shrincs.review/findings/FND-251864/) |
| `p521/include/secp521r1.h` | Added comments to selftest and context_static stating that static-context users should call selftest first. | [FND-186658](https://shrincs.review/findings/FND-186658/) |
| `p521/include/secp521r1.h` | Added an explanatory comment next to the SECP521R1_STATIC test describing why Windows clients of the static library must define it. | [FND-125514](https://shrincs.review/findings/FND-125514/) |
| `p521/README.md` | Added a Windows build note for -DSECP521R1_STATIC and a note about calling secp521r1_selftest before using the static context. | [FND-125514](https://shrincs.review/findings/FND-125514/) · [FND-186658](https://shrincs.review/findings/FND-186658/) |