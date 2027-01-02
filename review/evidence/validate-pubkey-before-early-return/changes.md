# Changes and sources — Load and validate pubkeys before early-returning on bad tweak or signature

tweak_mul returns early on tweak overflow and never loads the pubkey, so an invalid pubkey does not trigger illegal_callback, unlike tweak_add. schnorrsig_verify and adaptor_preverify likewise return before validating the pubkey or adaptor point. The fix loads keys first, combines results with non-short-circuit `&=`, and adds tests that count callback invocations.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/p521_impl.h` | tweak_mul now loads the pubkey before considering tweak overflow, matching tweak_add and always firing the illegal callback for a bad pubkey. | [FND-394003](https://shrincs.review/findings/FND-394003/) · [FND-394953](https://shrincs.review/findings/FND-394953/) |
| `p521/src/modules/schnorrsig/main_impl.h` | schnorrsig_verify and adaptor_preverify validate the pubkey and adaptor point first and combine results with &= instead of returning early on a malformed signature or short-circuiting. | [FND-394003](https://shrincs.review/findings/FND-394003/) |