# Changes and sources — Wipe leftover secret scalars and chain codes in HD functions

derive_pub never clears the tweak scalar t, which on one branch equals minus the parent key. derive_priv at depth 255 returns early and leaves parent scalar words on the stack. xpub_parse leaves its tmp buffer, which may hold an xpriv chain code and scalar, on failure. Each leak is fixed by wiping the temporary before returning.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/hd/main_impl.h` | derive_pub now wipes the tweak scalar, key id and staging struct on all returns. | [FND-120014](https://shrincs.review/findings/FND-120014/) |
| `p521/src/modules/hd/main_impl.h` | derive_priv returns early on depth 255 before loading the parent scalar, so no scalar words are left behind. | [FND-127402](https://shrincs.review/findings/FND-127402/) |
| `p521/src/modules/hd/main_impl.h` | xpub_parse wipes its input copy on both failure and success, matching xpriv_parse. | [FND-127629](https://shrincs.review/findings/FND-127629/) |