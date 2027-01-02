# Changes and sources — Add missing negative tests for pubkey parsing and Silent Payments failure paths

Public pubkey parse tests do not cover field-boundary rejection (x = p, x = 2^521, y = p) in the 67-byte compressed and 133-byte uncompressed/hybrid branches. Silent Payments failure tests check only the return value, so mutants that skip clearing the outputs pass the suite. Adding these assertions to test_verify.c closes both gaps without touching library code.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds a public parse test asserting x = p, x = 2^521 and y = p are rejected in the 67-byte compressed and 133-byte uncompressed/hybrid encodings. | [FND-384656](https://shrincs.review/findings/FND-384656/) |
| `p521/src/test_verify.c` | Adds checks that tampered-summary scans and an invalid-seckey sender call return 0 and leave n_found and all output structs zeroed. | [FND-384622](https://shrincs.review/findings/FND-384622/) |