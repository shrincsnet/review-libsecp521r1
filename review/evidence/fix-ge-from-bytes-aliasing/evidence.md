# Recorded evidence — Fix aliasing in p521_ge_from_bytes and cover off-curve decoder inputs

Question: Should p521_ge_from_bytes(_ext) parse both coordinates into temporaries before writing *r, and should the extended decoder's untrusted-input contract be documented and tested?

## FND-163226 — p521_ge_from_bytes(_ext) overwrites aliased buf+66 via r->x, corrupting y and accepting y>=p

- Severity: **low** · Reviews: 3
- Full record: [FND-163226](https://shrincs.review/findings/FND-163226/)

In libsecp521r1 group_impl.h, p521_ge_from_bytes writes r->x (72/80B on 9x58, 84/92B on 21x25) before reading buf+66 for r->y. When buf aliases r, writing r->x clobbers the top bytes of y on both backends, corrupting valid points and returning 1 on invalid y >= p.

### What is happening

A `p521_fe` occupies `72`/`80` bytes (`9x58`) or `84`/`92` bytes (`21x25`) — always more than `66` bytes. Because `p521_ge_from_bytes` writes `r->x` before reading `buf + 66` for `r->y`, an in-place call (`buf == (unsigned char *)r`) overwrites the top bytes of `y` before decoding them. Across both backends, this makes `p521_ge_from_bytes` and `p521_ge_from_bytes_ext` accept invalid `y >= p` with return `1`, corrupt valid `(0, y_even)` with return `1`, and falsely reject the generator `G`.

### Why it matters

All current in-tree callers (`p521/src/tests.c:508,512,519,520`) pass disjoint stack variables, so no public API triggers this today. It is a **low** defect: an edge-case internal API bug that fails open on `y >= p` and corrupts valid points on in-place calls, even on `9x58`.

## FND-180292 — Off-curve inputs untested for extended P-521 decoder

- Severity: **informational** · Reviews: 4
- Full record: [FND-180292](https://shrincs.review/findings/FND-180292/)

The extended P-521 byte decoder delegates to a canonical-field decoder without checking the curve equation and without repeating the caller warning; pinned tests feed only valid points, infinity and noncanonical x=p, never a canonical off-curve 132-byte pair.

### What is happening

This finding is about rbitcoin-org/libsecp521r1, not SHRINCS. A future in-tree module could use the extended decoder on untrusted bytes and receive a canonical but off-curve non-infinity point, overlooking the undocumented curve-check duty because the wrapper handles infinity itself and the tests never show an off-curve rejection.

### Why it matters

No production caller exists today and no runtime failure is demonstrated. The gap can mislead an implementer and leaves an internal deserializer boundary untested, which is an actionable documentation and coverage defect at informational level.
