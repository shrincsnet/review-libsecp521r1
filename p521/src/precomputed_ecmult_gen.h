/***********************************************************************
 * Copyright (c) Pieter Wuille, Gregory Maxwell, Peter Dettman         *
 * Distributed under the MIT software license, see the accompanying    *
 * file COPYING or https://www.opensource.org/licenses/mit-license.php.*
 ***********************************************************************/

#ifndef P521_PRECOMPUTED_ECMULT_GEN_H
#define P521_PRECOMPUTED_ECMULT_GEN_H

#include "group.h"
#include "util_local_visibility.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef EXHAUSTIVE_TEST_ORDER
/* 2 * 2 * 2 = 8 bits (>= 6 bits for order 61); tooth sums {+/-3/2, +/-5/2, +/-6, +/-10}
 * are never divisible by 7, 17, or 61, so no table entry hits infinity. */
#  undef COMB_BLOCKS
#  undef COMB_TEETH
#  define COMB_BLOCKS 2
#  define COMB_TEETH 2
#  define COMB_SPACING 2
#  define COMB_BITS 8
#  define COMB_POINTS 2
SECP256K1_LOCAL_VAR p521_ge_storage p521_ecmult_gen_prec_table[COMB_BLOCKS][COMB_POINTS];
#else
#  ifndef COMB_BLOCKS
#    define COMB_BLOCKS 11
#  endif
#  ifndef COMB_TEETH
#    define COMB_TEETH 6
#  endif
/* The checked-in table (precomputed_ecmult_gen.c) was generated for 11 blocks and 6 teeth.
 * Using other values with it would silently read the table with the wrong layout and
 * give wrong results, so refuse to build. The table generator defines
 * P521_PRECOMPUTE_ECMULT_GEN to be able to produce a table for other parameters. */
#  if !defined(P521_PRECOMPUTE_ECMULT_GEN) && (COMB_BLOCKS != 11 || COMB_TEETH != 6)
#    error "COMB_BLOCKS and COMB_TEETH must be 11 and 6 to match the checked-in precomputed_ecmult_gen.c; regenerate the table to use other values"
#  endif
/* Total comb bit capacity must be >= 521 bits.
 * Default: 11 * 6 * 8 = 528 bits (352 points, ~50 KB, 7 doublings + 88 CT adds). */
#  define COMB_RANGE ((P521_SC_BITS + COMB_BLOCKS * COMB_TEETH - 1) / (COMB_BLOCKS * COMB_TEETH))
#  define COMB_SPACING COMB_RANGE
#  define COMB_BITS (COMB_BLOCKS * COMB_TEETH * COMB_SPACING)
#  define COMB_POINTS (1 << (COMB_TEETH - 1))
SECP256K1_LOCAL_VAR const p521_ge_storage p521_ecmult_gen_prec_table[COMB_BLOCKS][COMB_POINTS];
#endif

#ifdef __cplusplus
}
#endif

#endif /* P521_PRECOMPUTED_ECMULT_GEN_H */
