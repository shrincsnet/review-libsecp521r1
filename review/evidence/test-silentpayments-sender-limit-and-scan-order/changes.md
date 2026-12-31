# Changes and sources — Add Silent Payments tests for the 2323-recipient limit and scan output ordering

No pinned test reaches the 2323-recipient limit, so its rejection and cleanup paths are untested. No pinned test would catch scan_outputs writing found_outputs by matched tx position instead of k. Add tests for both.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Add sender tests at 2323 and 2324 same-scan-key recipients and a multi-group case to cover the limit branch, output zeroing and order restoration. | [FND-163853](https://shrincs.review/findings/FND-163853/) |
| `p521/src/test_verify.c` | Add a scan test with reversed tx output order and distinct found_output objects to assert results are written at found_outputs[k]. | [FND-165005](https://shrincs.review/findings/FND-165005/) |