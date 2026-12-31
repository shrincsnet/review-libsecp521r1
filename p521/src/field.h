/***********************************************************************
 * Copyright (c) 2013, 2014 Pieter Wuille                              *
 * Distributed under the MIT software license, see the accompanying    *
 * file COPYING or https://www.opensource.org/licenses/mit-license.php.*
 ***********************************************************************/

#ifndef P521_FIELD_H
#define P521_FIELD_H

#include "util.h"
#include "curves/secp521r1.h"

/* Generic interface for p521_fe representing elements of F_p where
 * p = 2^521 - 1 (NIST P-521 / secp521r1).
 *
 * Properties tracked in VERIFY mode:
 * - magnitude: integer in [0, 32]
 * - normalized: 0 or 1; normalized == 1 implies magnitude <= 1 and value < p.
 */
#ifdef VERIFY
#  define P521_FE_VERIFY_FIELDS \
    int magnitude; \
    int normalized;
#else
#  define P521_FE_VERIFY_FIELDS
#endif

#if defined(SECP256K1_WIDEMUL_INT128)
#include "field_9x58.h"
#elif defined(SECP256K1_WIDEMUL_INT64)
#include "field_21x25.h"
#else
#error "Please select wide multiplication implementation"
#endif

#ifdef VERIFY
#define P521_FE_VERIFY_CONST , 1, 1
#define P521_FE_VERIFY_CONST_ZERO , 0, 1
#else
#define P521_FE_VERIFY_CONST
#define P521_FE_VERIFY_CONST_ZERO
#endif

#define P521_FE_CONST(limbs) {limbs P521_FE_VERIFY_CONST}
#define P521_FE_CONST_ZERO {{0} P521_FE_VERIFY_CONST_ZERO}

static const p521_fe p521_fe_one = P521_FE_CONST({1});

#ifndef VERIFY
#  define p521_fe_normalize p521_fe_impl_normalize
#  define p521_fe_normalize_weak p521_fe_impl_normalize_weak
#  define p521_fe_normalize_var p521_fe_impl_normalize_var
#  define p521_fe_normalizes_to_zero p521_fe_impl_normalizes_to_zero
#  define p521_fe_normalizes_to_zero_var p521_fe_impl_normalizes_to_zero_var
#  define p521_fe_set_int_unchecked p521_fe_impl_set_int
#  define p521_fe_is_zero p521_fe_impl_is_zero
#  define p521_fe_is_odd p521_fe_impl_is_odd
#  define p521_fe_cmp_var p521_fe_impl_cmp_var
#  define p521_fe_set_bytes_mod p521_fe_impl_set_bytes_mod
#  define p521_fe_set_bytes_limit p521_fe_impl_set_bytes_limit
#  define p521_fe_get_bytes p521_fe_impl_get_bytes
#  define p521_fe_negate_unchecked p521_fe_impl_negate_unchecked
#  define p521_fe_sub_unchecked p521_fe_impl_sub_unchecked
#  define p521_fe_sub2_unchecked p521_fe_impl_sub2_unchecked
#  define p521_fe_mul_int_unchecked p521_fe_impl_mul_int_unchecked
#  define p521_fe_add p521_fe_impl_add
#  define p521_fe_mul p521_fe_impl_mul
#  define p521_fe_sqr p521_fe_impl_sqr
#  define p521_fe_cmov p521_fe_impl_cmov
#  define p521_fe_to_storage p521_fe_impl_to_storage
#  define p521_fe_from_storage p521_fe_impl_from_storage
#  define p521_fe_inv p521_fe_impl_inv
#  define p521_fe_inv_var p521_fe_impl_inv_var
#  define p521_fe_get_bounds p521_fe_impl_get_bounds
#  define p521_fe_half p521_fe_impl_half
#  define p521_fe_add_int p521_fe_impl_add_int
#  define p521_fe_is_square_var p521_fe_impl_is_square_var
#endif

/* Magnitude is a bound on how far a limb representation may exceed its
 * canonical form. Operations below state the magnitudes they accept and
 * produce. Violating them is only detected in VERIFY builds; ordinary builds
 * silently compute wrong values.
 *
 * normalize: input magnitude <= 32; output is fully reduced (< p) with
 * magnitude 1. */
static void p521_fe_normalize(p521_fe *r);
/* Output has magnitude 1 but is not necessarily fully reduced. */
static void p521_fe_normalize_weak(p521_fe *r);
static void p521_fe_normalize_var(p521_fe *r);
/* Returns 1 if r is congruent to 0 mod p, without modifying r. */
static int p521_fe_normalizes_to_zero(const p521_fe *r);
static int p521_fe_normalizes_to_zero_var(const p521_fe *r);

#define p521_fe_set_int(r, a) ASSERT_INT_CONST_AND_DO(a, p521_fe_set_int_unchecked(r, a))
static void p521_fe_set_int_unchecked(p521_fe *r, int a);
static void p521_fe_clear(p521_fe *a);
/* is_zero, is_odd, cmp_var, get_bytes and to_storage require a normalized
 * input (checked only in VERIFY builds). */
static int p521_fe_is_zero(const p521_fe *a);
static int p521_fe_is_odd(const p521_fe *a);
static int p521_fe_equal(const p521_fe *a, const p521_fe *b);
static int p521_fe_cmp_var(const p521_fe *a, const p521_fe *b);

static void p521_fe_set_bytes_mod(p521_fe *r, const unsigned char *a);
static int p521_fe_set_bytes_limit(p521_fe *r, const unsigned char *a);
static void p521_fe_get_bytes(unsigned char *r, const p521_fe *a);

#define p521_fe_negate(r, a, m) ASSERT_INT_CONST_AND_DO(m, p521_fe_negate_unchecked(r, a, m))
/* r = -a. The magnitude of a must be <= m (0 <= m <= 31). The result has
 * magnitude m + 1. */
static void p521_fe_negate_unchecked(p521_fe *r, const p521_fe *a, int m);

#define p521_fe_sub(r, a, b, m) ASSERT_INT_CONST_AND_DO(m, p521_fe_sub_unchecked(r, a, b, m))
/* r = a - b. The magnitude of b must be <= m (0 <= m <= 31). The result has
 * magnitude a.magnitude + m + 1, which must not exceed 32. */
static void p521_fe_sub_unchecked(p521_fe *r, const p521_fe *a, const p521_fe *b, int m);

#define p521_fe_sub2(r, a, b, m) ASSERT_INT_CONST_AND_DO(m, p521_fe_sub2_unchecked(r, a, b, m))
/* r = a - 2*b. The magnitude of b must be <= m (0 <= m <= 15). The result
 * has magnitude a.magnitude + 2*m + 1, which must not exceed 32. */
static void p521_fe_sub2_unchecked(p521_fe *r, const p521_fe *a, const p521_fe *b, int m);

#define p521_fe_mul_int(r, a) ASSERT_INT_CONST_AND_DO(a, p521_fe_mul_int_unchecked(r, a))
/* r *= a for a constant 0 <= a <= 32. The new magnitude is a * r.magnitude,
 * which must not exceed 32. */
static void p521_fe_mul_int_unchecked(p521_fe *r, int a);

/* r += a. The new magnitude is r.magnitude + a.magnitude, which must not
 * exceed 32. */
static void p521_fe_add(p521_fe *r, const p521_fe *a);
/* r = a * b. The magnitude of both a and b must be <= 8; the 9x58 kernel can
 * overflow its accumulators beyond that and, without VERIFY, returns wrong
 * values silently. The result has magnitude 1.
 * r may alias a, but r must not alias b and a must not be the same object as
 * b (use p521_fe_sqr for squaring). */
static void p521_fe_mul(p521_fe *r, const p521_fe *a, const p521_fe * SECP256K1_RESTRICT b);
/* r = a^2. The magnitude of a must be <= 8 (see p521_fe_mul). The result has
 * magnitude 1. r may alias a. */
static void p521_fe_sqr(p521_fe *r, const p521_fe *a);
/* Square root, using p == 3 (mod 4). The magnitude of a must be <= 8 and r
 * must not alias a. Returns 1 if a is a square, in which case r^2 == a.
 * Otherwise returns 0 and r^2 == -a. */
static int p521_fe_sqrt(p521_fe * SECP256K1_RESTRICT r, const p521_fe * SECP256K1_RESTRICT a);
/* r = 1/a (constant time). The inverse of 0 is 0. The result is normalized.
 * inv_var is the variable-time equivalent and must only see public data. */
static void p521_fe_inv(p521_fe *r, const p521_fe *a);
static void p521_fe_inv_var(p521_fe *r, const p521_fe *a);
static int p521_fe_is_square_var(const p521_fe *x);
static void p521_fe_to_storage(p521_fe_storage *r, const p521_fe *a);
static void p521_fe_from_storage(p521_fe *r, const p521_fe_storage *a);
static void p521_fe_storage_cmov(p521_fe_storage *r, const p521_fe_storage *a, int flag);
/* Constant-time conditional move: r = a if flag is 1, unchanged if flag is 0.
 * flag must be 0 or 1. */
static void p521_fe_cmov(p521_fe *r, const p521_fe *a, int flag);
/* r /= 2. The magnitude of r must be <= 16. The new magnitude is
 * (r.magnitude >> 1) + 1. */
static void p521_fe_half(p521_fe *r);
static void p521_fe_get_bounds(p521_fe *r, int m);
/* r += a for a constant 0 <= a <= 0x7FFF. Raises the magnitude by 1. */
static void p521_fe_add_int(p521_fe *r, int a);

#define P521_FE_VERIFY(a) p521_fe_verify(a)
#define P521_FE_VERIFY_MAGNITUDE(a, m) p521_fe_verify_magnitude(a, m)
static void p521_fe_verify(const p521_fe *a);
static void p521_fe_verify_magnitude(const p521_fe *a, int m);

#endif /* P521_FIELD_H */
