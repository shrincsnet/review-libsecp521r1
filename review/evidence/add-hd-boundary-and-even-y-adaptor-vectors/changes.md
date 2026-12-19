# Changes and sources — Add HD boundary-index and even-y adaptor test vectors

HD vectors only use indices 0x80000007 and 0x2a, leaving the normal/hardened boundary untested. The adaptor vectors use 5G and 7G, which both have odd y, so even-y T_pt is never covered. Generate new vectors with reference.py and wire them into the test runners.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Derives HD children at indices 0, 0x7fffffff, 0x80000000 and 0xffffffff, checks private/public agreement on normal indices, rejection of public derivation on hardened ones, and that the four children differ. | [FND-112756](https://shrincs.review/findings/FND-112756/) |
| `p521/src/test_verify.c` | Adds a full adaptor presign/preverify/adapt/extract round trip with 1*G, which has even y, to cover the even-parity adaptor point that the 5G and 7G vectors (both odd y) miss. | [FND-116443](https://shrincs.review/findings/FND-116443/) |