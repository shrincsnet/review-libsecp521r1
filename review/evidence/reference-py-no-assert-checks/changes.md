# Changes and sources — Make reference.py check_all robust under python3 -O

Under python3 -O all 28 checks are stripped, so a broken reference or corrupted vectors still print MATCH and exit 0. Explicit comparisons that exit non-zero fix this.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/reference.py` | check_all now exits with an error when Python optimization is enabled, so stripped asserts can no longer produce a false MATCH and exit code 0. | [FND-389147](https://shrincs.review/findings/FND-389147/) |
| `p521/tools/test_reference_optimize.py` | Adds a test that running reference.py under python -O fails and never prints the MATCH line. | [FND-389147](https://shrincs.review/findings/FND-389147/) |