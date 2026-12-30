# Changes and sources — Document adaptor adapt output and extract NULL-adaptor-point requirements

The adapt comment omits that return 1 can write 66 zero bytes for s and that return 0 zeroes all 132 output bytes. The extract comment does not warn that a NULL adaptor_point skips the t*G check.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/include/secp521r1_schnorrsig.h` | Spell out the adapt output on success (including s == 0) and the all-zero output on failure, so the return value is the only way to tell them apart. | [FND-121092](https://shrincs.review/findings/FND-121092/) |
| `p521/include/secp521r1_schnorrsig.h` | Warn that a NULL adaptor point skips the t*G check and that callers must verify sig132 and presig132 first. | [FND-289015](https://shrincs.review/findings/FND-289015/) |