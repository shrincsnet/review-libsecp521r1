# Recorded evidence — Replace bare assert with explicit exceptions in the Python reference

Question: Should reference.py raise ValueError instead of using bare assert, so input checks survive python3 -O?

## FND-306681 — libsecp521r1 Python reference relies on bare assert for MuSig2 and HD checks

- Severity: **low** · Reviews: 3
- Full record: [FND-306681](https://shrincs.review/findings/FND-306681/)

p521/tools/reference.py:189-321 uses bare `assert` for participant decoding in musig_keyagg(), hardened-index rejection in hd_child_pub(), seed length in hd_master(), and aux32 length in schnorr_mask_secret(); python3 -O strips these checks.

### What is happening

Python removes bare `assert` statements under `-O` or `PYTHONOPTIMIZE=1`. In `musig_keyagg()`, a failed participant decode is no longer rejected with `AssertionError` at line 276; its point contribution becomes the group identity via `point_mul(None, a)` and `point_add(Q, None)` while its encoding remains in the list digest and weight processing, allowing an aggregate to be returned when remaining explicit checks succeed. In `hd_child_pub()`, representable hardened indices `2^31 <= index < 2^32` run the `"hd/normal"` path instead of failing with `AssertionError` (whereas `hd_child_priv()` selects `"hd/hardened"`). `hd_master()` and `schnorr_mask_secret()` likewise lose their length guards.

### Why it matters

Yes. Running `p521/tools/reference.py` under `-O` disables `AssertionError` rejection on invalid MuSig2 participant keys, hardened HD public indices, and wrong-length seeds or `aux32` inputs. No defect in the C89 library is established.
