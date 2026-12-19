# Changes and sources — Make gen_curve.py write generated headers atomically

The script opens secp521r1.h for writing before emit_secp521r1_h() runs, and writes both headers directly. A failure can leave a truncated or mismatched pair of headers. Render both in memory, write to temporary files, and rename only after both succeed.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/gen_curve.py` | Emit both header strings first, then write them through same-directory temp files with fsync and os.replace, cleaning up temp files on failure so existing headers are never truncated or mismatched. | [FND-114918](https://shrincs.review/findings/FND-114918/) |
| `p521/tools/test_gen_curve_atomic.py` | Add tests that inject emitter failures and confirm the existing headers stay byte-identical with no leftover temp files, and that a normal run replaces both. | [FND-114918](https://shrincs.review/findings/FND-114918/) |