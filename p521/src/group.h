/***********************************************************************
 * Copyright (c) 2013, 2014 Pieter Wuille                              *
 * Distributed under the MIT software license, see the accompanying    *
 * file COPYING or https://www.opensource.org/licenses/mit-license.php.*
 ***********************************************************************/

#ifndef P521_GROUP_H
#define P521_GROUP_H

#include "field.h"

/* Affine point on NIST P-521: y^2 = x^3 - 3*x + b (mod 2^521 - 1). */
typedef struct {
    p521_fe x;
    p521_fe y;
    int infinity;
} p521_ge;

/* Jacobian point (actual affine x = X/Z^2, y = Y/Z^3). */
typedef struct {
    p521_fe x;
    p521_fe y;
    p521_fe z;
    int infinity;
} p521_gej;

#define P521_GEJ_CONST_INFINITY {P521_FE_CONST_ZERO, P521_FE_CONST_ZERO, P521_FE_CONST_ZERO, 1}

typedef struct {
    p521_fe_storage x;
    p521_fe_storage y;
} p521_ge_storage;

#define P521_GE_X_MAGNITUDE_MAX  4
#define P521_GE_Y_MAGNITUDE_MAX  3
#define P521_GEJ_X_MAGNITUDE_MAX 4
#define P521_GEJ_Y_MAGNITUDE_MAX 4
#define P521_GEJ_Z_MAGNITUDE_MAX 1

static void p521_ge_set_xy(p521_ge *r, const p521_fe *x, const p521_fe *y);
static int p521_ge_set_xo_var(p521_ge *r, const p521_fe *x, int odd);
static int p521_ge_x_on_curve_var(const p521_fe *x);
static int p521_ge_x_frac_on_curve_var(const p521_fe *xn, const p521_fe *xd);
static int p521_ge_is_infinity(const p521_ge *a);
static int p521_ge_is_valid_var(const p521_ge *a);
static void p521_ge_neg(p521_ge *r, const p521_ge *a);
/* Convert a Jacobian point to affine (constant time). Also rescales a in
 * place so that a->z == 1, which is why a is not const. */
static void p521_ge_set_gej(p521_ge *r, p521_gej *a);
/* Variable-time version of p521_ge_set_gej. Handles a being infinity. */
static void p521_ge_set_gej_var(p521_ge *r, p521_gej *a);
/* Batch conversion of len Jacobian points to affine with a single inversion.
 * None of the inputs may be infinity (use the _var version if some may be). */
static void p521_ge_set_all_gej(p521_ge *r, const p521_gej *a, size_t len);
static void p521_ge_set_all_gej_var(p521_ge *r, const p521_gej *a, size_t len);
/* Rescale a by zi (the inverse of a Z coordinate): r = (a->x*zi^2, a->y*zi^3).
 * a must not be infinity. The same holds for p521_ge_set_gej_zinv. */
static void p521_ge_set_ge_zinv(p521_ge *r, const p521_ge *a, const p521_fe *zi);
static void p521_ge_set_gej_zinv(p521_ge *r, const p521_gej *a, const p521_fe *zi);
static void p521_ge_table_set_globalz(size_t len, p521_ge *a, const p521_fe *zr);
static int p521_ge_eq_var(const p521_ge *a, const p521_ge *b);
static void p521_ge_set_infinity(p521_ge *r);
static void p521_gej_set_infinity(p521_gej *r);
static void p521_gej_set_ge(p521_gej *r, const p521_ge *a);
static int p521_gej_eq_var(const p521_gej *a, const p521_gej *b);
/* Returns whether the affine x coordinate of a equals x. a must not be
 * infinity. */
static int p521_gej_eq_x_var(const p521_fe *x, const p521_gej *a);
static void p521_gej_neg(p521_gej *r, const p521_gej *a);
static int p521_gej_is_infinity(const p521_gej *a);
/* r = 2*a (constant time). r may alias a. */
static void p521_gej_double(p521_gej *r, const p521_gej *a);
/* r = 2*a (variable time). If rzr is non-NULL it is set so that
 * r->z = a->z * rzr, or to 1 when a is infinity. */
static void p521_gej_double_var(p521_gej *r, const p521_gej *a, p521_fe *rzr);
/* r = a + b (variable time). Handles doubling and infinity inputs. If rzr is
 * non-NULL it is set so that r->z = a->z * rzr; in that case a must not be
 * infinity. */
static void p521_gej_add_var(p521_gej *r, const p521_gej *a, const p521_gej *b, p521_fe *rzr);
/* r = a + b (constant time, unified formula). a may be infinity and may equal
 * +-b, but b must NOT be infinity: this is only checked in VERIFY builds and
 * otherwise yields a wrong point silently. r may alias a. */
static void p521_gej_add_ge(p521_gej *r, const p521_gej *a, const p521_ge *b);
/* r = a + b (variable time). Handles doubling and infinity inputs. If rzr is
 * non-NULL it is set so that r->z = a->z * rzr; in that case a must not be
 * infinity. */
static void p521_gej_add_ge_var(p521_gej *r, const p521_gej *a, const p521_ge *b, p521_fe *rzr);
/* r = a + b (variable time), where b->x and b->y are Jacobian coordinates
 * whose Z coordinate is 1/bzinv. bzinv must really be the inverse of that Z
 * (and nonzero); a wrong value silently gives a wrong sum, even with VERIFY
 * enabled. */
static void p521_gej_add_zinv_var(p521_gej *r, const p521_gej *a, const p521_ge *b, const p521_fe *bzinv);
static void p521_gej_clear(p521_gej *r);
static void p521_ge_clear(p521_ge *r);
/* a must not be infinity. */
static void p521_ge_to_storage(p521_ge_storage *r, const p521_ge *a);
static void p521_ge_from_storage(p521_ge *r, const p521_ge_storage *a);
static void p521_ge_storage_cmov(p521_ge_storage *r, const p521_ge_storage *a, int flag);
/* Multiply the Z coordinate by s and adjust X and Y (by s^2 and s^3) so that
 * the point stays the same. s must be nonzero. */
static void p521_gej_rescale(p521_gej *r, const p521_fe *s);
static void p521_ge_to_bytes(unsigned char *buf, const p521_ge *a);
static int p521_ge_from_bytes(p521_ge *r, const unsigned char *buf);
static void p521_ge_to_bytes_ext(unsigned char *data, const p521_ge *ge);
static int p521_ge_from_bytes_ext(p521_ge *ge, const unsigned char *data);

#ifdef VERIFY
static void p521_ge_verify(const p521_ge *a);
static void p521_gej_verify(const p521_gej *a);
#define P521_GE_VERIFY(a) p521_ge_verify(a)
#define P521_GEJ_VERIFY(a) p521_gej_verify(a)
#else
#define P521_GE_VERIFY(a) do { (void)(a); } while (0)
#define P521_GEJ_VERIFY(a) do { (void)(a); } while (0)
#endif

#endif /* P521_GROUP_H */
