# Recorded evidence — Add HD boundary-index and even-y adaptor test vectors

Question: Should the HD and adaptor vector sets cover child indices 0, 0x7fffffff, 0x80000000 and 0xffffffff and an even-y adaptor point?

## FND-112756 — HD child derivation tests omit boundary indices 0x00000000, 0x7fffffff, 0x80000000 and 0xffffffff

- Severity: **informational** · Reviews: 2
- Full record: [FND-112756](https://shrincs.review/findings/FND-112756/)

The HD test vectors and runners exercise only child indices 0x80000007 (hardened 7) and 0x0000002a (normal 42). No automated test calls derivation with 0x00000000, 0x7fffffff, 0x80000000 or 0xffffffff, leaving the normal/hardened bit boundary and uint32 extremes untested.

### What is happening

Automated tests do not cover the child index boundary values `0x00000000`, `0x7fffffff`, `0x80000000` and `0xffffffff` for both normal and hardened derivation paths. `p521/src/ctime_tests.c` repeats only the hardened-7 call, `p521/tools/reference.py` checks only `(1 << 31) + 7` and `42`, and the fuzzer calls only extended-key parse and serialize. No test drives `secp521r1_hd_derive_priv` with a normal index at `0x7fffffff`, a hardened index at `0x80000000` or `0xffffffff`, or either path at `0x00000000`.

### Why it matters

The derivation code checks bit 31 for the hardened branch and writes the index as four big-endian bytes, and static reading found no boundary mishandling. The consequence is test coverage only: a regression in the hardened-bit test or index encoding at the extreme values would not be caught by the current automated vectors. No permutation or key-recovery effect is claimed.

## FND-116443 — Both 5G and 7G adaptor vectors have odd y; parity-coverage claim is false

- Severity: **informational** · Reviews: 3
- Full record: [FND-116443](https://shrincs.review/findings/FND-116443/)

GRV-077403 claims the Roasbeef adaptor vectors test even-y 5G and odd-y 7G points, covering both packed66 parities of T_pt. In fact both 5G and 7G have odd y (byte 0 = 0x80); the even/odd vector names reflect presignature R parity (0x01 vs 0x80), leaving even-y T untested there.

### What is happening

Both `5G` and `7G` on NIST P-521 have odd `y`-coordinates. In `p521/src/testdata/roasbeef_vectors.h` (lines 310-316 and 346-352) and `p521/vectors/roasbeef_packed66/adaptor.txt` (lines 2 and 6), both adaptor encodings start with byte `0x80` (odd-`y` bit set). The `even` and `odd` vector names instead reflect the `y`-parity of the presignature point `R = k*G + T` (leading byte `0x01` even vs `0x80` odd). Neither vector tests an even-`y` adaptor point.

### Why it matters

Yes, at informational severity. A reader or implementer relying on that audit would mistakenly assume `test_verify.c` already tests both `y`-parity encodings (`0` and `1`) of the adaptor point `T_pt`, when even-`y` `T_pt` is untested there.
