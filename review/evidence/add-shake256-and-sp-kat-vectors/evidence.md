# Recorded evidence — Add independent known-answer vectors for SHAKE256 padding and Silent Payments tags

Question: Should tests pin the SHAKE256 135-byte padding boundary and the sp/* hash outputs against independently computed vectors?

## FND-247902 — No shipped test exercises p521_shake256_finalize at the 135-byte single-byte padding boundary

- Severity: **informational** · Reviews: 4
- Full record: [FND-247902](https://shrincs.review/findings/FND-247902/)

In rbitcoin-org/libsecp521r1, p521_shake256_finalize correctly XORs 0x1f and 0x80 into byte 135 (0x9f) at st->pos == 135, but no shipped test or known-answer vector reaches absorbed length congruent to 135 modulo 136, leaving single-byte pad10*1 regressions undetected.

### What is happening

This finding is about the external NIST P-521 reference library `rbitcoin-org/libsecp521r1` rather than SHRINCS itself: no shipped deterministic test or known-answer vector drives `p521_shake256_finalize` with `st->pos` equal to 135. Across `p521_selftest_passes` (`p521/src/p521_impl.h` lines 89-118), `p521/src/test_verify.c`, `p521/src/ctime_tests.c`, `p521/src/tests.c`, `p521/src/tests_exhaustive.c`, `p521/src/tests_exhaustive_order_impl.h`, and `p521/src/test_link.c`, every absorbed input length has remainder 0..132 modulo 136, never 135. Meanwhile `p521/fuzz/fuzz_p521.c` checks only boolean return codes and never checks a digest against an oracle.

### Why it matters

The code handles `st->pos == 135` correctly, but the shipped tests cannot catch regressions at that single-byte padding boundary. Flushing an extra block after writing `0x1f`, or omitting `0x80` when `st->pos == 135`, leaves all other input lengths unchanged so every shipped test passes while lengths congruent to 135 modulo 136 diverge from FIPS 202.

## FND-242114 — Silent Payments tests check only round-trip self-consistency, leaving sp/* SHAKE256 tags unpinned

- Severity: **informational** · Reviews: 3
- Full record: [FND-242114](https://shrincs.review/findings/FND-242114/)

No test or vector ties p521_shake256_v4_init out_len to p521_shake256_v4_finish, and unlike HD, Schnorr, and Adaptor, all three Silent Payments v4 hash sites (sp/inputs, sp/sharedsecret, sp/label) lack independent known-answer vectors; unilateral out_len or tag edits pass every shipped test.

### What is happening

No runtime check, unit test, or vector ties `v4_init` and `v4_finish` lengths together. Unlike HD, Schnorr, and Adaptor — which are guarded by external known-answer vectors in `p521/src/test_verify.c` — none of the three Silent Payments hash sites (`sp/inputs`, `sp/sharedsecret`, `sp/label`) has an independent known-answer vector anywhere in the repository. `test_silentpayments` (`test_verify.c`, lines 478–618) checks only round-trip self-consistency through the same internal hash helpers.

### Why it matters

Yes for test coverage and cross-implementation interoperability. Because sender, scanner, and label creation share the same helpers, changing `out_len` in `v4_init` alone (for example `66` to `64`), altering a domain tag, or changing framing at any Silent Payments site still passes every shipped test while silently diverging from the documented specification.
