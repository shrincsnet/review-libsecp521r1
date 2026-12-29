# Changes and sources — Add non-NULL argument checks to the internal keypair loader

The loader dereferences its arguments without the checks used by sibling functions. All six current callers pass valid pointers, so this is a defense-in-depth fix.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/extrakeys/main_impl.h` | Validate ctx, keypair and pk as non-NULL at the top of the keypair loader, matching sibling functions, and document the caller requirement. | [FND-322704](https://shrincs.review/findings/FND-322704/) |