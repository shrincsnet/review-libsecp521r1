# Recorded evidence — Fix table-generator limb formatting, array indexing, tooth bound and OOM leak

Question: Should the table-generator programs be fixed so they are portable, free of undefined behavior, bounds-checked at compile time, and leak-free on allocation failure?

## FND-115624 — precompute_ecmult_gen.c truncates 32-bit limbs on 16-bit int builds

- Severity: **low** · Reviews: 2
- Full record: [FND-115624](https://shrincs.review/findings/FND-115624/)

p521/src/precompute_ecmult_gen.c:32 casts uint32_t limbs to (unsigned int) with %x, truncating them modulo 2^16 on 16-bit int hosts. Since src/assumptions.h:23-27 only checks UINT_MAX <= UINT32_MAX, regenerating p521_ecmult_gen_prec_table silently emits corrupted constants.

### What is happening

The assumption header caps unsigned integers at thirty-two bits but never enforces a thirty-two-bit minimum, so a sixteen-bit integer platform passes all compile-time checks. On such a platform, casting a thirty-two-bit limb to an unsigned integer reduces it modulo sixty-five thousand five hundred thirty-six, discarding the upper sixteen bits. Because the generator writes these truncated values directly into the C source file for the precomputed generator table, the resulting elliptic-curve constants are silently corrupted rather than causing a build failure.

### Why it matters

If the precomputed table is regenerated on a sixteen-bit integer host, every generator scalar multiplication using that table will compute wrong elliptic-curve points, breaking signatures and key generation without any compiler error.

## FND-116124 — Passing &table[0][0] to p521_ecmult_gen_compute_table indexes past inner array bounds (ISO C 6.5.6p8 UB)

- Severity: **low** · Reviews: 3
- Full record: [FND-116124](https://shrincs.review/findings/FND-116124/)

In libsecp521r1, precompute_ecmult_gen.c L41-43 passes &table[0][0] of p521_ge_storage[11][32] to p521_ecmult_gen_compute_table, which writes indices 0..351 (320 past table[0]). Strict aliasing holds, but ISO C 6.5.6p8 bounds UB occurs (and repeats in tests_exhaustive_order_impl.h L379).

### What is happening

This is about ISO C array bounds in `libsecp521r1`. Strict aliasing (ISO C 6.5p7) is **not** violated because every store uses the element's exact type `p521_ge_storage`. However, `&table[0][0]` points into the inner array `table[0]` (`32` elements), so indexing `i = 32..351` (`320` elements past `table[0]`) is undefined behavior under ISO C89 3.3.6 / C99-C23 6.5.6p8 and Annex J.2. The same pattern repeats at `p521/src/tests_exhaustive_order_impl.h` line 379 on a `[2][2]` table. Upstream `src/precompute_ecmult_gen.c` lines 33-34 avoids this by using a flat 1D buffer.

### Why it matters

Only as C-standard conformance and compiler defence in depth. Neither file is linked into `libsecp521r1.a`, physical memory is contiguous, and Apple Clang 21 UBSan/ASan runs cleanly. Still, Clang 21 already tracks `__builtin_object_size(&table[0][0], 1) == 4608` (`sizeof(table[0])`) versus `50688` written, and strict subobject checks (GCC `-Warray-bounds=2`, `-fsanitize=bounds-strict`, CHERI, or aggressive loop optimization after inlining) may diagnose or miscompile `i >= 32`.

## FND-115372 — COMB_TEETH lacks compile-time [1,8] bound, allowing OOB write in generator

- Severity: **low** · Reviews: 3
- Full record: [FND-115372](https://shrincs.review/findings/FND-115372/)

p521/src/precomputed_ecmult_gen.h allows arbitrary -DCOMB_TEETH overrides without a compile-time [1,8] guard. The only check is a VERIFY_CHECK in the table generator, compiled away without -DVERIFY, permitting tooth_pts[8] out-of-bounds writes when COMB_TEETH=9.

### What is happening

In the P-521 header, the comb-table teeth macro defaults to six or two but has no preprocessor range guard rejecting values outside one through eight. The only bounds check lives inside the offline table generator as a debug-only verification macro that compiles away when verification assertions are disabled. The runtime multiplication loop has no teeth guard at all. Consequently, compiling the generator with nine teeth and without verification assertions compiles cleanly and writes past the end of an eight-element point array.

### Why it matters

Shipped default and exhaustive test configurations remain safe, so standard builds are unaffected. However, anyone overriding the teeth parameter in a non-verification build silently triggers out-of-bounds memory writes in the generator and unguarded shifts at runtime.

## FND-113772 — precompute_ecmult OOM branch returns without freeing the surviving table allocation

- Severity: **informational** · Reviews: 2
- Full record: [FND-113772](https://shrincs.review/findings/FND-113772/)

In p521/src/precompute_ecmult.c main, lines 59-62 return 1 if either table allocation at lines 57-58 fails, without freeing the allocation that succeeded; the fopen failure and success paths both free both tables, so the OOM path is the only asymmetric exit.

### What is happening

When exactly one allocation succeeds, that table, 2048 point
entries at the default window size, is never freed. The other two
exits in the same function free both tables: the file-open
failure path at lines 69-70 and the success path at lines 86-87.
The out-of-memory path is the only asymmetric exit, and because
freeing a null pointer is a no-op in C, it could free both
pointers unconditionally with no extra test.

### Why it matters

Only a little, which is why this is informational. This is a
build-time generator, and it returns 1 immediately, so the
operating system reclaims the memory on exit. No library caller
or secret is involved. The cost is noise: leak sanitizers and
static analyzers flag the generator, and the pattern is the kind
that gets copied into long-lived code where it would matter.
