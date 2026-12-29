/***********************************************************************
 * Copyright (c) 2013, 2014 Pieter Wuille                              *
 * Distributed under the MIT software license, see the accompanying    *
 * file COPYING or https://www.opensource.org/licenses/mit-license.php.*
 ***********************************************************************/

#ifndef P521_FIELD_REPR_IMPL_H
#define P521_FIELD_REPR_IMPL_H

#include "checkmem.h"
#include "util.h"
#include "field.h"
#include "modinv64_impl.h"
#include "int128.h"
#include "int128_impl.h"
#include "curves/secp521r1_field_mul.h"

#ifdef VERIFY
static void p521_fe_impl_verify(const p521_fe *a) {
    const uint64_t *d = a->n;
    int m = a->normalized ? 1 : 2 * a->magnitude;
    int i;
    for (i = 0; i < 8; i++) {
        VERIFY_CHECK(d[i] <= P521_FE_M * (uint64_t)m);
    }
    VERIFY_CHECK(d[8] <= P521_FE_TOPM * (uint64_t)m);
    if (a->normalized) {
        /* Value must be strictly less than p = 2^521 - 1 (not all ones). */
        uint64_t all = d[0] & d[1] & d[2] & d[3] & d[4] & d[5] & d[6] & d[7];
        VERIFY_CHECK(!((all == P521_FE_M) && (d[8] == P521_FE_TOPM)));
    }
}
#endif

static void p521_fe_impl_get_bounds(p521_fe *r, int m) {
    int i;
    for (i = 0; i < 8; i++) {
        r->n[i] = P521_FE_M * (uint64_t)(2 * m);
    }
    r->n[8] = P521_FE_TOPM * (uint64_t)(2 * m);
}

static void p521_fe_impl_normalize(p521_fe *r) {
    uint64_t t[9], m, x;
    int i;
    for (i = 0; i < 9; i++) t[i] = r->n[i];

    /* First pass: fold bits above 521 (2^521 == 1 mod p) and carry once. */
    x = t[8] >> 57; t[8] &= P521_FE_TOPM;
    t[0] += x;
    m = P521_FE_M;
    for (i = 0; i < 8; i++) {
        t[i + 1] += t[i] >> 58;
        t[i] &= P521_FE_M;
        m &= t[i];
    }

    /* At most a single carry at bit 57 of t[8] (total < 2*p). */
    VERIFY_CHECK((t[8] >> 58) == 0);

    /* T >= p = 2^521 - 1 iff (t[8] >> 57) != 0 OR (t[8] == TOPM && m == M). */
    x = (t[8] >> 57) | (uint64_t)((int)(t[8] == P521_FE_TOPM) & (int)(m == P521_FE_M));

    /* Constant-time final reduction: T - (2^521 - 1) = (T + 1) - 2^521. */
    t[0] += x;
    for (i = 0; i < 8; i++) {
        t[i + 1] += t[i] >> 58;
        t[i] &= P521_FE_M;
    }

    VERIFY_CHECK((t[8] >> 57) == x);
    t[8] &= P521_FE_TOPM;

    for (i = 0; i < 9; i++) r->n[i] = t[i];
    secp256k1_memclear_explicit(t, sizeof(t));
}

static void p521_fe_impl_normalize_weak(p521_fe *r) {
    uint64_t t[9], x;
    int i;
    for (i = 0; i < 9; i++) t[i] = r->n[i];
    x = t[8] >> 57; t[8] &= P521_FE_TOPM;

    t[0] += x;
    for (i = 0; i < 8; i++) {
        t[i + 1] += t[i] >> 58;
        t[i] &= P521_FE_M;
    }

    for (i = 0; i < 9; i++) r->n[i] = t[i];
    secp256k1_memclear_explicit(t, sizeof(t));
}

static void p521_fe_impl_normalize_var(p521_fe *r) {
    uint64_t t[9], m, x;
    int i;
    for (i = 0; i < 9; i++) t[i] = r->n[i];

    x = t[8] >> 57; t[8] &= P521_FE_TOPM;
    t[0] += x;
    m = P521_FE_M;
    for (i = 0; i < 8; i++) {
        t[i + 1] += t[i] >> 58;
        t[i] &= P521_FE_M;
        m &= t[i];
    }

    VERIFY_CHECK((t[8] >> 58) == 0);

    if ((t[8] >> 57) != 0 || ((t[8] == P521_FE_TOPM) && (m == P521_FE_M))) {
        t[0] += 1;
        for (i = 0; i < 8; i++) {
            t[i + 1] += t[i] >> 58;
            t[i] &= P521_FE_M;
        }
        VERIFY_CHECK((t[8] >> 57) == 1);
        t[8] &= P521_FE_TOPM;
    }

    for (i = 0; i < 9; i++) r->n[i] = t[i];
    secp256k1_memclear_explicit(t, sizeof(t));
}

static int p521_fe_impl_normalizes_to_zero(const p521_fe *r) {
    uint64_t t[9], z0 = 0, z1 = P521_FE_M, x;
    int i, ret;
    for (i = 0; i < 9; i++) t[i] = r->n[i];

    x = t[8] >> 57; t[8] &= P521_FE_TOPM;
    t[0] += x;
    for (i = 0; i < 8; i++) {
        t[i + 1] += t[i] >> 58;
        t[i] &= P521_FE_M;
        z0 |= t[i];
        z1 &= t[i];
    }
    z0 |= t[8];

    ret = (int)(z0 == 0) | ((int)(z1 == P521_FE_M) & (int)(t[8] == P521_FE_TOPM));
    secp256k1_memclear_explicit(t, sizeof(t));
    return ret;
}

static int p521_fe_impl_normalizes_to_zero_var(const p521_fe *r) {
    return p521_fe_impl_normalizes_to_zero(r);
}

SECP256K1_INLINE static void p521_fe_impl_set_int(p521_fe *r, int a) {
    r->n[0] = (uint64_t)a;
    r->n[1] = r->n[2] = r->n[3] = r->n[4] = 0;
    r->n[5] = r->n[6] = r->n[7] = r->n[8] = 0;
}

SECP256K1_INLINE static void p521_fe_impl_add_int(p521_fe *r, int a) {
    r->n[0] += (uint64_t)a;
}

SECP256K1_INLINE static int p521_fe_impl_is_zero(const p521_fe *a) {
    const uint64_t *t = a->n;
    return (t[0] | t[1] | t[2] | t[3] | t[4] | t[5] | t[6] | t[7] | t[8]) == 0;
}

SECP256K1_INLINE static int p521_fe_impl_is_odd(const p521_fe *a) {
    return (int)(a->n[0] & 1);
}

static int p521_fe_impl_cmp_var(const p521_fe *a, const p521_fe *b) {
    int i;
    for (i = 8; i >= 0; i--) {
        if (a->n[i] > b->n[i]) return 1;
        if (a->n[i] < b->n[i]) return -1;
    }
    return 0;
}

static void p521_fe_unpack_words(uint64_t *d, const uint64_t *w) {
    d[0] =   w[0]                         & P521_FE_M;
    d[1] = ((w[0] >> 58) | (w[1] <<  6))  & P521_FE_M;
    d[2] = ((w[1] >> 52) | (w[2] << 12))  & P521_FE_M;
    d[3] = ((w[2] >> 46) | (w[3] << 18))  & P521_FE_M;
    d[4] = ((w[3] >> 40) | (w[4] << 24))  & P521_FE_M;
    d[5] = ((w[4] >> 34) | (w[5] << 30))  & P521_FE_M;
    d[6] = ((w[5] >> 28) | (w[6] << 36))  & P521_FE_M;
    d[7] = ((w[6] >> 22) | (w[7] << 42))  & P521_FE_M;
    d[8] =  (w[7] >> 16) | ((w[8] & 0x1ffULL) << 48);
}

static void p521_fe_pack_words(uint64_t *w, const uint64_t *d) {
    w[0] =  d[0]        | (d[1] << 58);
    w[1] = (d[1] >>  6) | (d[2] << 52);
    w[2] = (d[2] >> 12) | (d[3] << 46);
    w[3] = (d[3] >> 18) | (d[4] << 40);
    w[4] = (d[4] >> 24) | (d[5] << 34);
    w[5] = (d[5] >> 30) | (d[6] << 28);
    w[6] = (d[6] >> 36) | (d[7] << 22);
    w[7] = (d[7] >> 42) | (d[8] << 16);
    w[8] =  d[8] >> 48;
}

static void p521_bytes_to_words(uint64_t *w, const unsigned char *a) {
    int i;
    for (i = 0; i < 8; i++) {
        w[i] = secp256k1_read_be64(a + 2 + 8 * (7 - i));
    }
    w[8] = ((uint64_t)a[0] << 8) | (uint64_t)a[1];
}

static void p521_fe_impl_set_bytes_mod(p521_fe *r, const unsigned char *a) {
    uint64_t w[9];
    uint64_t hi;
    p521_bytes_to_words(w, a);
    hi = w[8] >> 9; /* top 7 bits (2^521 == 1 mod p) */
    p521_fe_unpack_words(r->n, w);
    r->n[0] += hi;
    secp256k1_memclear_explicit(w, sizeof(w));
}

static int p521_fe_impl_set_bytes_limit(p521_fe *r, const unsigned char *a) {
    uint64_t w[9];
    uint64_t all;
    int overflow;
    p521_bytes_to_words(w, a);
    p521_fe_unpack_words(r->n, w);
    all = r->n[0] & r->n[1] & r->n[2] & r->n[3] & r->n[4] & r->n[5] & r->n[6] & r->n[7];
    overflow = (int)((w[8] >> 9) != 0) | ((int)(all == P521_FE_M) & (int)(r->n[8] == P521_FE_TOPM));
    secp256k1_memclear_explicit(w, sizeof(w));
    return !overflow;
}

static void p521_fe_impl_get_bytes(unsigned char *r, const p521_fe *a) {
    uint64_t w[9];
    int i;
    p521_fe_pack_words(w, a->n);
    r[0] = (unsigned char)(w[8] >> 8);
    r[1] = (unsigned char)(w[8] & 0xffU);
    for (i = 0; i < 8; i++) {
        secp256k1_write_be64(r + 2 + 8 * (7 - i), w[i]);
    }
    secp256k1_memclear_explicit(w, sizeof(w));
}

SECP256K1_INLINE static void p521_fe_impl_negate_unchecked(p521_fe *r, const p521_fe *a, int m) {
    uint64_t k = (uint64_t)(2 * (m + 1));
    uint64_t c = P521_FE_M * k;
    int i;
    for (i = 0; i < 8; i++) {
        r->n[i] = c - a->n[i];
    }
    r->n[8] = P521_FE_TOPM * k - a->n[8];
}

SECP256K1_INLINE static void p521_fe_impl_sub_unchecked(p521_fe *r, const p521_fe *a, const p521_fe *b, int m) {
    uint64_t k = (uint64_t)(2 * (m + 1));
    uint64_t c = P521_FE_M * k;
    int i;
    for (i = 0; i < 8; i++) {
        r->n[i] = a->n[i] + c - b->n[i];
    }
    r->n[8] = a->n[8] + P521_FE_TOPM * k - b->n[8];
}

SECP256K1_INLINE static void p521_fe_impl_sub2_unchecked(p521_fe *r, const p521_fe *a, const p521_fe *b, int m) {
    uint64_t k = (uint64_t)(2 * (2 * m + 1));
    uint64_t c = P521_FE_M * k;
    int i;
    for (i = 0; i < 8; i++) {
        r->n[i] = a->n[i] + c - (b->n[i] << 1);
    }
    r->n[8] = a->n[8] + P521_FE_TOPM * k - (b->n[8] << 1);
}

SECP256K1_INLINE static void p521_fe_impl_mul_int_unchecked(p521_fe *r, int a) {
    uint64_t f = (uint64_t)a;
    int i;
    for (i = 0; i < 9; i++) {
        r->n[i] *= f;
    }
}

SECP256K1_INLINE static void p521_fe_impl_add(p521_fe *r, const p521_fe *a) {
    int i;
    for (i = 0; i < 9; i++) {
        r->n[i] += a->n[i];
    }
}

SECP256K1_INLINE static void p521_fe_impl_mul(p521_fe *r, const p521_fe *a, const p521_fe * SECP256K1_RESTRICT b) {
    p521_fe_mul_inner(r->n, a->n, b->n);
}

SECP256K1_INLINE static void p521_fe_impl_sqr(p521_fe *r, const p521_fe *a) {
    p521_fe_sqr_inner(r->n, a->n);
}

static SECP256K1_INLINE void p521_fe_impl_cmov(p521_fe *r, const p521_fe *a, int flag) {
    uint64_t mask0, mask1;
    volatile int vflag = flag;
    int i;
    SECP256K1_CHECKMEM_CHECK_VERIFY(r->n, sizeof(r->n));
    mask0 = (uint64_t)vflag + ~((uint64_t)0);
    mask1 = ~mask0;
    for (i = 0; i < 9; i++) {
        r->n[i] = (r->n[i] & mask0) | (a->n[i] & mask1);
    }
}

static SECP256K1_INLINE void p521_fe_impl_to_storage(p521_fe_storage *r, const p521_fe *a) {
    p521_fe_pack_words(r->n, a->n);
}

static SECP256K1_INLINE void p521_fe_impl_from_storage(p521_fe *r, const p521_fe_storage *a) {
    p521_fe_unpack_words(r->n, a->n);
}

static SECP256K1_INLINE void p521_fe_storage_cmov(p521_fe_storage *r, const p521_fe_storage *a, int flag) {
    uint64_t mask0, mask1;
    volatile int vflag = flag;
    int i;
    VERIFY_CHECK(flag == 0 || flag == 1);
    SECP256K1_CHECKMEM_CHECK_VERIFY(r->n, sizeof(r->n));
    mask0 = (uint64_t)vflag + ~((uint64_t)0);
    mask1 = ~mask0;
    for (i = 0; i < 9; i++) {
        r->n[i] = (r->n[i] & mask0) | (a->n[i] & mask1);
    }
}

static void p521_fe_to_signed62(p521_modinv64_signed62 *r, const p521_fe *a) {
    const uint64_t M62 = UINT64_MAX >> 2;
    const uint64_t *d = a->n;
    r->v[0] = (int64_t)(( d[0]        | (d[1] << 58)) & M62);
    r->v[1] = (int64_t)(((d[1] >>  4) | (d[2] << 54)) & M62);
    r->v[2] = (int64_t)(((d[2] >>  8) | (d[3] << 50)) & M62);
    r->v[3] = (int64_t)(((d[3] >> 12) | (d[4] << 46)) & M62);
    r->v[4] = (int64_t)(((d[4] >> 16) | (d[5] << 42)) & M62);
    r->v[5] = (int64_t)(((d[5] >> 20) | (d[6] << 38)) & M62);
    r->v[6] = (int64_t)(((d[6] >> 24) | (d[7] << 34)) & M62);
    r->v[7] = (int64_t)(((d[7] >> 28) | (d[8] << 30)) & M62);
    r->v[8] = (int64_t)(  d[8] >> 32);
}

static void p521_fe_from_signed62(p521_fe *r, const p521_modinv64_signed62 *a) {
    uint64_t v0 = (uint64_t)a->v[0], v1 = (uint64_t)a->v[1], v2 = (uint64_t)a->v[2];
    uint64_t v3 = (uint64_t)a->v[3], v4 = (uint64_t)a->v[4], v5 = (uint64_t)a->v[5];
    uint64_t v6 = (uint64_t)a->v[6], v7 = (uint64_t)a->v[7], v8 = (uint64_t)a->v[8];
    r->n[0] =   v0                         & P521_FE_M;
    r->n[1] = ((v0 >> 58) | (v1 <<  4))    & P521_FE_M;
    r->n[2] = ((v1 >> 54) | (v2 <<  8))    & P521_FE_M;
    r->n[3] = ((v2 >> 50) | (v3 << 12))    & P521_FE_M;
    r->n[4] = ((v3 >> 46) | (v4 << 16))    & P521_FE_M;
    r->n[5] = ((v4 >> 42) | (v5 << 20))    & P521_FE_M;
    r->n[6] = ((v5 >> 38) | (v6 << 24))    & P521_FE_M;
    r->n[7] = ((v6 >> 34) | (v7 << 28))    & P521_FE_M;
    r->n[8] =  (v7 >> 30) | (v8 << 32);
}

static const p521_modinv64_modinfo p521_const_modinfo_fe = {
    {P521_MODINV64_P},
    P521_MODINV64_P_INV62
};

static void p521_fe_impl_inv(p521_fe *r, const p521_fe *x) {
    p521_fe tmp = *x;
    p521_modinv64_signed62 s;
    p521_fe_normalize(&tmp);
    p521_fe_to_signed62(&s, &tmp);
    p521_modinv64(&s, &p521_const_modinfo_fe);
    p521_fe_from_signed62(r, &s);
    secp256k1_memclear_explicit(&s, sizeof(s));
    secp256k1_memclear_explicit(&tmp, sizeof(tmp));
}

static void p521_fe_impl_inv_var(p521_fe *r, const p521_fe *x) {
    p521_fe tmp = *x;
    p521_modinv64_signed62 s;
    p521_fe_normalize_var(&tmp);
    p521_fe_to_signed62(&s, &tmp);
    p521_modinv64_var(&s, &p521_const_modinfo_fe);
    p521_fe_from_signed62(r, &s);
}

static int p521_fe_impl_is_square_var(const p521_fe *x) {
    p521_fe tmp = *x;
    p521_modinv64_signed62 s;
    int ret;
    p521_fe_normalize_var(&tmp);
    if (p521_fe_is_zero(&tmp)) {
        return 1;
    }
    p521_fe_to_signed62(&s, &tmp);
    ret = p521_jacobi64_maybe_var(&s, &p521_const_modinfo_fe);
    if (ret == 0) {
        p521_fe dummy;
        return p521_fe_sqrt(&dummy, &tmp);
    }
    return ret == 1;
}

static void p521_fe_impl_half(p521_fe *r) {
    uint64_t t[9];
    uint64_t mask = -(r->n[0] & 1);
    uint64_t one = P521_FE_M & mask;
    int i;
    for (i = 0; i < 8; i++) t[i] = r->n[i] + one;
    t[8] = r->n[8] + (P521_FE_TOPM & mask);
    VERIFY_CHECK((t[0] & 1) == 0);
    for (i = 0; i < 8; i++) {
        r->n[i] = (t[i] >> 1) + ((t[i + 1] & 1) << 57);
    }
    r->n[8] = t[8] >> 1;
    secp256k1_memclear_explicit(t, sizeof(t));
}

#endif /* P521_FIELD_REPR_IMPL_H */
