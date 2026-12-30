# Recorded evidence — Pin multi-block SHAKE256 and ElligatorSquared ECDH outputs against reference vectors

Question: Should tests compare the tagged SHAKE256 output for 137 or more bytes and the ellsq_xdh shared-X bytes against independently generated vectors?

## FND-154255 — No shipped test pins a secp521r1_tagged_shake256 output of 137 bytes or more against an oracle

- Severity: **informational** · Reviews: 3
- Full record: [FND-154255](https://shrincs.review/findings/FND-154255/)

In libsecp521r1, secp521r1_tagged_shake256 is tested only at test_verify.c lines 890-892 with outlen 0 and 16 without checking output bytes, and all other v4 SHAKE256 tests squeeze at most 130 bytes, leaving the multi-block (>136-byte rate) squeeze loop unpinned against any oracle.

### What is happening

This finding is about `libsecp521r1`'s SHAKE256 test coverage rather than SHRINCS itself. Across `test_verify.c` and `tests.c`, `secp521r1_tagged_shake256` is called only three times (at `test_verify.c` lines 890–892) with `outlen` values `0`, `16`, and `16`, asserting only `== 1` without comparing a single output byte against an independent oracle. Because all other `v4` SHAKE256 vectors (`hd/master`, `hd/hardened`, `hd/normal`) squeeze at most 130 bytes, no shipped test pins a `secp521r1_tagged_shake256` output of 137 bytes or more across the 136-byte rate boundary.

### Why it matters

Any bug in the second-block Keccak-f[1600] squeeze transition or multi-block byte extraction (for `outlen >= 137`) would pass every test in `test_verify.c` and `tests.c` undetected.

## FND-170009 — ElligatorSquared x-only ECDH never checks its 66-byte shared-X encoding against a vector

- Severity: **informational** · Reviews: 3
- Full record: [FND-170009](https://shrincs.review/findings/FND-170009/)

secp521r1_ellsq_xdh passes its 66-byte shared-X buffer to the hash callback, but no test records or compares x66 with a fixed value. test_verify.c checks only party equality, NULL-hashfp equality and NULL-prefix return; plain secp521r1_ecdh has ecdh_raw_x66_cb and 662 Wycheproof shared-X vectors.

### What is happening

This finding is about the libsecp521r1 test suite, not SHRINCS. No pinned test records `x66` or compares it with a value computed outside the library. `p521/src/test_verify.c`, lines 620-676, calls `secp521r1_ellsq_xdh` only with the built-in bip324 and prefix functions or NULL, and checks party equality, default-function equality and a NULL-prefix return. The only raw-`x66` callback, `ecdh_raw_x66_cb` at lines 110-115, is used only with `secp521r1_ecdh`, where 662 Wycheproof vectors compare `out66` with stored shared X values at lines 127-140. `p521/src/ctime_tests.c`, lines 423, 433 and 517, checks only return codes.

### Why it matters

A wrong shared-point X coordinate, byte order, or offset would leave the two-party equality checks passing, since both calls run the same code on the same point. The encoding is part of the callback contract and the plain ECDH path has vector coverage, so this is a concrete test-coverage gap.
