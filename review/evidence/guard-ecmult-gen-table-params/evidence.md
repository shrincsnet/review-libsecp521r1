# Recorded evidence — Fail the build when generator table parameters do not match the checked-in table

Question: Should the generated precomputed_ecmult_gen.h embed a preprocessor check so that building with COMB_BLOCKS or COMB_TEETH values different from those used to generate the table fails at compile time?

## FND-109911 — Checked-in generator table is not tied to COMB_BLOCKS and COMB_TEETH; other values build and give wrong keys

- Severity: **low** · Reviews: 2
- Full record: [FND-109911](https://shrincs.review/findings/FND-109911/)

precomputed_ecmult_gen.h lets COMB_BLOCKS and COMB_TEETH be overridden, but the checked-in table is for 11 and 6 and nothing checks that. With 12 or 7, or the parent library's default 43 and 6, the build has no diagnostics and secp521r1_ec_pubkey_create returns 1 with a value not on the curve.

### What is happening

This is about the libsecp521r1 C library, not about SHRINCS itself. Nothing ties the checked-in
table to the values the code is compiled with. Built with another COMB_BLOCKS or COMB_TEETH, the
table file still compiles and p521_ecmult_gen reads the old data with the new layout. For larger
values the compiler says nothing and the missing entries are zero. Every multiplication by the
generator is then wrong, while secp521r1_ec_pubkey_create and secp521r1_keypair_create still
return 1.

### Why it matters

Only for a build that sets the two macros. The header invites that, and the library this code
was ported from sets the same two names, to other values, in its own build. Such a build hands
out public keys that do not belong to their secret keys. Signing with them returns 0, and the
library's own tests fail.
