# Changes and sources — Correct README build-flag and stack-usage claims

The README says the library compiles cleanly with -std=c89 -pedantic-errors -Werror, but that fails with 342 long long errors plus unused-function errors unless -Wno-long-long and -Wno-unused-function are added. The stack table also omits signing and pre-signing, and its peak figures sum only the named frames, so measured use is 0.8-2.2 KB higher.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/README.md` | The C89 bullet now lists -Wno-long-long and -Wno-unused-function, which the build needs, and says the public headers compile without them. | [FND-120620](https://shrincs.review/findings/FND-120620/) |
| `p521/README.md` | Added measured stack rows for Schnorr signing and adaptor pre-signing, which run the verification chain under their own frames. | [FND-120707](https://shrincs.review/findings/FND-120707/) |
| `p521/README.md` | Relabeled the estimated peak rows as sums of the named frames and added measured whole-call figures for the 9×58 verify paths. | [FND-124793](https://shrincs.review/findings/FND-124793/) |