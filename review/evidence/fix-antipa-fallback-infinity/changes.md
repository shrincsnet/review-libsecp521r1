# Changes and sources — Handle infinity entries in global-Z table normalization for the Antipa fallback

In the fallback path, set_globalz calls p521_ge_set_ge_zinv on every table entry. For infinity entries this aborts under VERIFY or clears the infinity flag, which leads to wrong finite results. Skipping infinity entries or avoiding global-Z on such tables fixes it.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/group_impl.h` | Skip infinity entries when rescaling the odd-multiples table so their infinity flag is preserved and the VERIFY non-infinity check is not hit. | [FND-143336](https://shrincs.review/findings/FND-143336/) |