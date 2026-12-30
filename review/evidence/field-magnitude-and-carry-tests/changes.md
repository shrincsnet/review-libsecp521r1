# Changes and sources — Add field tests that actually exercise high-magnitude carry paths and sqr(2^520)

Several current tests are vacuous. The p-1 plus one test triggers no cascade, the get_bounds-based operands are all multiples of p, and nothing squares 2^520. This PR adds operands with non-zero residues at high magnitude and a limb-0 overflow test, and asserts p+1 reduces to 1.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Replace the zero-residue worst-case block with non-zero-residue magnitude 8/16/32 operands, including the 16p-1 operand that reaches the maximum fold carry. | [FND-174451](https://shrincs.review/findings/FND-174451/) · [FND-143818](https://shrincs.review/findings/FND-143818/) |
| `p521/src/tests.c` | Add a real nine-limb carry cascade test (p+1 normalizes to 1) and correct the comment on the p-1 plus one check, which does not carry between limbs. | [FND-118755](https://shrincs.review/findings/FND-118755/) |
| `p521/src/tests.c` | Directly square 2^520 and check that the result is 2^519. | [FND-118608](https://shrincs.review/findings/FND-118608/) |