# Changes and sources — Declassify the xpub chain code in hd_xpub_from_xpriv and test derive_pub under ctime

xpub_from_xpriv declassifies only the derived point. The chain code copied from secret-derived data stays marked secret, so Valgrind constant-time checks fail when derive_pub passes it to variable-time code. Declassify the copied bytes in the library, drop the manual DEFINE workaround in ctime_tests.c, and add a derive_pub case there.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/hd/main_impl.h` | Declassify the 80-byte public header (including the chain code) emitted by xpub_from_xpriv so later variable-time public derivation is valid under constant-time checking. | [FND-153682](https://shrincs.review/findings/FND-153682/) |
| `p521/src/ctime_tests.c` | Remove the manual define of the whole xpub and add a derive_pub call to prove the library handles declassification itself. | [FND-153682](https://shrincs.review/findings/FND-153682/) |