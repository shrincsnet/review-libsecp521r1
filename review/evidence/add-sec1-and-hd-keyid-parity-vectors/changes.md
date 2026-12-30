# Changes and sources — Add vectors for compressed SEC1 export and HD key IDs on edge-case packed keys

The four packed keys with 65 trailing zero bytes are never exported as compressed SEC1, and no test compares the output to an independent value. The HD key-ID vectors only use packed66 byte 0 values where bit 7 equals bit 0, so a parity/top-bit mix-up would go unnoticed. The PR adds independently computed expected bytes for both and cross-checks the packed66 and compressed SEC1 import routes.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Compare compressed SEC1 export of the four zero-tailed packed keys against hand-written 67-byte values and round-trip each back to the packed key. | [FND-155192](https://shrincs.review/findings/FND-155192/) |
| `p521/src/test_verify.c` | Check HD key IDs for k=1 and k=n-1 across packed66 import, compressed SEC1 import and a direct hash, and compare the previously unused normal-child ID vector. | [FND-155777](https://shrincs.review/findings/FND-155777/) |
| `p521/doc/hd.md` | Document that key IDs are identical across import formats and that the k=1 and k=n-1 rows are covered. | [FND-155777](https://shrincs.review/findings/FND-155777/) |