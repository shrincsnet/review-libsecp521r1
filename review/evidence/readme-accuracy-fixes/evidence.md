# Recorded evidence — Correct README build-flag and stack-usage claims

Question: Should the README's C89 flag claim and stack table be corrected to match what builds and what is measured?

## FND-120620 — README says the library compiles cleanly with -std=c89 -pedantic-errors -Werror; it gives 342 long long errors

- Severity: **informational** · Reviews: 2
- Full record: [FND-120620](https://shrincs.review/findings/FND-120620/)

p521/README.md states a flag set under which libsecp521r1 compiles cleanly. With exactly those flags gcc 14.2 and clang 19 reject secp521r1.c: 342 long long diagnostics plus 14 unused-function errors. The Makefile and CI add -Wno-long-long -Wno-unused-function, which the README omits.

### What is happening

This is about the libsecp521r1 P-521 library, not the SHRINCS scheme. With exactly the README's flags, gcc 14.2
and clang 19 refuse to compile `secp521r1.c`: 342 errors for `long long` constants (the `ULL` suffixes on limb
constants and hash round constants), and, once those are silenced, 14 errors for unused static functions. The
two options that make the build pass are in the Makefile and the CI script but not in the README sentence.

### Why it matters

Only as documentation. Someone who copies the README's flag list into their own build gets a failing compile,
and "strict C89" overstates the case: the 64-bit constants need `long long`, which C89 does not have. The built
library is unaffected.

## FND-120707 — README stack table lists Schnorr verification as the peak chain, but signing and pre-signing go deeper

- Severity: **informational** · Reviews: 2
- Full record: [FND-120707](https://shrincs.review/findings/FND-120707/)

The stack table in libsecp521r1's README has no row for signing. secp521r1_schnorrsig_sign and secp521r1_adaptor_presign verify their own output, so they run the whole verification chain below their own frames: measured 13.6 and 14.6 KB by default against the listed 12.6 KB.

### What is happening

This is about the P-521 library libsecp521r1, not about SHRINCS. The table has no row for signing. `secp521r1_schnorrsig_sign` and `secp521r1_adaptor_presign` verify their own output before returning (`p521/src/modules/schnorrsig/main_impl.h`, lines 72-78 and 184-189), so the whole verification chain runs below their own frames. Measured, signing uses 13.6 KB and pre-signing 14.6 KB by default (14.9 and 16.1 KB on `21×25`), and 7.2 and 8.2 KB (7.7 and 8.8 KB) at the recommended setting.

### Why it matters

For someone sizing a signer's stack from the table, yes: a hardware wallet signs, and the listed peak is 0.9 to 2.1 KB below what signing and pre-signing use. Nothing is wrong in the code, and the listed verification figures are upper bounds of what I measured.

## FND-124793 — README stack table: peak-chain figures sum only the frames a row names; measured use is 0.8 to 2.2 KB higher

- Severity: **informational** · Reviews: 3
- Full record: [FND-124793](https://shrincs.review/findings/FND-124793/)

Each peak-chain figure in libsecp521r1's README is the sum of the frames of the functions its row names. The calls go deeper. Measured two ways with gcc -O2: Schnorr verify 13.6 KB (listed 12.6), MuSig2 key aggregation 10.5 (8.4), ECDSA verify 9.4 (7.3); at P521_WINDOW_A=4: 7.2, 7.8, 6.7 KB.

### What is happening

This is about the libsecp521r1 P-521 library, not the SHRINCS scheme. Each peak figure is the sum of the
frames of the functions its row names, and stops there. The calls go deeper: `p521_ecmult`, the last
function named in two of the rows, calls three more levels. Measured in two independent ways, the public
calls use 13.6, 10.5 and 9.4 KB by default, and 7.2, 7.8 and 6.7 KB with `-DP521_WINDOW_A=4`.

### Why it matters

For correctness, no. The table exists so that an integrator can size a stack, and it understates three
public calls by 0.8 to 2.2 KB. With `-DP521_WINDOW_A=4`, the setting recommended for small devices, ECDSA
verification needs 6.7 KB against the listed 4.6 KB, which is 46% more. The README's 16 KB example still
fits every measured call at that setting.
