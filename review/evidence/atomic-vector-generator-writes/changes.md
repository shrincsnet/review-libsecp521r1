# Changes and sources — Write generated headers atomically in the p521 Python tools

The generator scripts open committed headers with open(..., 'w'). For example, gen_moduledata.py truncates roasbeef_vectors.h before reading any input. The Makefile also lacks .DELETE_ON_ERROR. A failure partway through leaves a corrupt header in the tree.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/atomic_write.py` | New shared helper that writes to a sibling temp file, fsyncs, and swaps it in with os.replace so a failure never leaves a truncated header. | [FND-207480](https://shrincs.review/findings/FND-207480/) |
| `p521/tools/gen_moduledata.py` | Parse every vector file and build the whole header in memory before replacing roasbeef_vectors.h atomically, instead of truncating it first. | [FND-207480](https://shrincs.review/findings/FND-207480/) |
| `p521/tools/gen_curve.py` | Build both generated headers before writing and write each one atomically. | [FND-207480](https://shrincs.review/findings/FND-207480/) |
| `p521/Makefile` | Add .DELETE_ON_ERROR so a recipe that fails partway does not leave a half-written target. | [FND-207480](https://shrincs.review/findings/FND-207480/) |
| `p521/tools/test_atomic_write.py` | Unit tests showing the helper replaces content, that a failed replace keeps the old file and leaves no temp file, and that bad vector input leaves the old header intact. | [FND-207480](https://shrincs.review/findings/FND-207480/) |