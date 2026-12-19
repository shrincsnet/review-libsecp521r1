# Changes and sources — Fuzz adaptor preverify with an independent adaptor point

Case 2 of the P-521 fuzz harness calls secp521r1_adaptor_preverify(..., &pk, &pk), so only the P == T case is ever tested. Parse a second 66-byte point from the input and pass it as the adaptor point, so the other cancellation paths get coverage.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/fuzz/fuzz_p521.c` | Case 2 parses an independent adaptor point from extra input bytes and passes it to adaptor_preverify, with the message offset moved to buf + 264. | [FND-116107](https://shrincs.review/findings/FND-116107/) |
| `p521/fuzz/fuzz_p521.c` | Enlarged the standalone runner's input buffer so inputs long enough for the new case 2 layout can be generated. | [FND-116107](https://shrincs.review/findings/FND-116107/) |