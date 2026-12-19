# Changes and sources — Allow scan_outputs with a label_context but no label_lookup

The header describes label_lookup and label_context as independently optional. The implementation calls ARG_CHECK(label_lookup != NULL) whenever label_context is non-NULL, so a documented legal call aborts under the default illegal callback. Remove the pairing check and scan without labels when label_lookup is NULL.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/silentpayments/main_impl.h` | Removed the check that required label_lookup whenever label_context was set, so the documented optional arguments no longer trigger the illegal-argument path. | [FND-110840](https://shrincs.review/findings/FND-110840/) |