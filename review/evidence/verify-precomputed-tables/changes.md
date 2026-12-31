# Changes and sources — Add independent verification of all shipped precomputed P-521 tables

No current test checks the shipped precomputed tables against an independent implementation. Over 71% of p521_pre_g_261 entries are never read by make check or check-ctime, and the comb table is only exercised at selected scalars. Add a check that recomputes every entry and compares it to the committed C tables.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/reference.py` | Added a --verify-tables mode that parses the shipped p521_pre_g and p521_pre_g_261 tables and compares every entry with independent pure-Python point arithmetic; default behaviour is unchanged. | [FND-243821](https://shrincs.review/findings/FND-243821/) · [FND-115705](https://shrincs.review/findings/FND-115705/) |