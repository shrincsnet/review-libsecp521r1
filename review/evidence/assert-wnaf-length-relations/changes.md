# Changes and sources — Assert wNAF length relations in the curve generator

The generator emits the four wNAF length constants as literals, and the only guard is a C static assert on a weaker relation. Add the two missing assertions to check_bounds() so a bad curve parameter fails at generation time.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/gen_curve.py` | Define the scalar width, split, and wNAF length constants once, assert WNAF_LEN == SC_BITS + 1 and WNAF_HALF_LEN >= SC_SPLIT_G + 1 in check_bounds(), and emit the header from those same values; the emitted header is unchanged. | [FND-195730](https://shrincs.review/findings/FND-195730/) |