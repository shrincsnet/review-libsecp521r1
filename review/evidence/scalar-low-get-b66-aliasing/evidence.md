# Recorded evidence — Fix p521_scalar_get_b66 in the exhaustive-test scalar when output overlaps input

Question: Should the low-order test scalar's p521_scalar_get_b66 read *a into a local before clearing the output buffer?

## FND-357206 — p521_scalar_get_b66 in scalar_low_impl.h zeroes the scalar and emits wrong bytes when bin overlaps a

- Severity: **low** · Reviews: 2
- Full record: [FND-357206](https://shrincs.review/findings/FND-357206/)

In libsecp521r1 at 5576d1da, p521_scalar_get_b66 (p521/src/scalar_low_impl.h:112-119) memsets 66 bytes at bin before reading *a at L115-118. Under EXHAUSTIVE_TEST_ORDER p521_scalar is a 4-byte uint32_t; if a lies inside bin, L114 clears *a and the output is all zero (scalar 1 serializes as 0).

### What is happening

The whole-buffer `memset` at L114 executes before any read of `*a`. If the
caller's `a` lies inside the 66-byte `bin` buffer, the memset clears the small
scalar object before L115-118 read it. For a scalar holding 1, the 66-byte
output becomes all zero instead of ending in `0x01`, and the scalar object is
modified from 1 to 0. Disjoint buffers behave as documented.

### Why it matters

Disjoint calls are correct and both exhaustive-test call sites
(tests_exhaustive_order_impl.h L48-52 and L82) pass separate local objects, so
no in-tree caller is affected today. The hazard is the caller-selected overlap
that the declaration neither forbids nor documents, the same wrong-value class
accepted at low severity for the production scalar serializer
(`p521/src/scalar_impl.h` L242-250) and the 21x25 field byte helpers
(`p521/src/field_21x25_impl.h`). The helper exists only in EXHAUSTIVE_TEST_ORDER
builds (scalar_impl.h L13-15). No memory outside the caller's 66-byte buffer is
written.
