# Recorded evidence — Fix exhaustive tests: alignment-dependent scratch size and missing small-group key check

Question: Should the exhaustive tests use ALIGNMENT-1 instead of a hardcoded 16, and should key parsing in exhaustive builds reject points outside the small tested group as upstream does?

## FND-268324 — Exhaustive Strauss scratch test hardcodes 16-byte alignment and fails when ALIGNMENT is 34 or more

- Severity: **informational** · Reviews: 3
- Full record: [FND-268324](https://shrincs.review/findings/FND-268324/)

In libsecp521r1, test_ecmult_multi_scratch hardcodes 16 bytes per object instead of ALIGNMENT - 1 in chunk3_size, so CHECK(p521_strauss_max_points == 3) at tests_exhaustive.c:117 fails whenever ALIGNMENT >= 34 (e.g., GCC AVX-512 builds with __BIGGEST_ALIGNMENT__ == 64).

### What is happening

This finding is about `libsecp521r1`, not SHRINCS itself. Line 109 hardcodes 16 bytes per object instead of `ALIGNMENT - 1`. With `P521_STRAUSS_SCRATCH_OBJECTS` equal to 8, `p521_strauss_max_points` leaves `3 * per_pt + 264 - 8 * ALIGNMENT` bytes after `fixed_bytes`. For `ALIGNMENT` of 34 or more, that margin is negative with magnitude below `per_pt`, so integer division returns 2 and line 117 aborts.

### Why it matters

The library itself stays correct using two-point chunks, with no security effect. However, GCC on x86-64 defines `__BIGGEST_ALIGNMENT__` as 64 with `-mavx512f`, `-march=x86-64-v4`, or `-march=native` on AVX-512 hosts (Clang x86-64 stays at 16), breaking `make check`, `make check-tests`, and `make bench`.

## FND-328964 — libsecp521r1 exhaustive-order builds accept public keys outside the tested group; its upstream rejects them

- Severity: **informational** · Reviews: 2
- Full record: [FND-328964](https://shrincs.review/findings/FND-328964/)

libsecp521r1 calls its exhaustive test curves prime-order (7, 17, 61), but over 2^521-1 each has about 2^521 points. Upstream libsecp256k1 rejects parsed keys outside the small group in such builds; the port dropped that check, so key parsing accepts points the model cannot represent.

### What is happening

This finding is about the libsecp521r1 P-521 library, not SHRINCS itself. No curve over that field has 7, 17 or 61 points: each test curve has about 2^521 points, and only its generator has the small order, as the curve header, lines 5-6, says. Upstream libsecp256k1 handles this: in such builds its key parser rejects points that the test order does not send to infinity. The port drops that check, so key parsing in an order-17 build accepts curve points outside the 17-element group, for example the header's own order-61 generator.

### Why it matters

Only test builds are affected; production P-521 has cofactor 1, where upstream's check always passes. In small-order builds, however, scalars are reduced modulo 17, so for such a point scalar 18 and scalar 1 give different results, and any test fed parsed keys checks arithmetic the model cannot represent.
