# Recorded evidence — Make gen_curve.py write generated headers atomically

Question: Should gen_curve.py build both header strings before opening any output file and replace the headers atomically?

## FND-114918 — gen_curve.py truncates the first generated header before emission and writes both headers non-atomically

- Severity: **low** · Reviews: 3
- Full record: [FND-114918](https://shrincs.review/findings/FND-114918/)

In rbitcoin-org/libsecp521r1 at 5576d1da, p521/tools/gen_curve.py opens secp521r1.h with mode w before evaluating emit_secp521r1_h() and writes both headers directly without temporary files or rename. A failure leaves secp521r1.h truncated or mismatched with secp521r1_field_mul.h.

### What is happening

This finding concerns the Python generator p521/tools/gen_curve.py, not the SHRINCS protocol. Because the first output file is opened and truncated before emit_secp521r1_h() runs, an exception or interruption during emission leaves secp521r1.h empty or partial while secp521r1_field_mul.h is unchanged. A later failure while building or writing the second header leaves the new secp521r1.h paired with an old or missing secp521r1_field_mul.h.

### Why it matters

Output is deterministic for supported Python versions on one platform, but failure handling is not atomic. A developer or CI job that hits an assertion, write error or interrupt is left with a truncated or inconsistent source tree; a build can then use mismatched curve constants and field multiplication code or fail confusingly. There is no direct runtime security impact once the files are regenerated.
