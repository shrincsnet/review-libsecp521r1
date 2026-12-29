/***********************************************************************
 * Copyright (c) 2021 Jonas Nick                                       *
 * Distributed under the MIT software license, see the accompanying    *
 * file COPYING or https://www.opensource.org/licenses/mit-license.php.*
 ***********************************************************************/

#ifndef SECP521R1_MODULE_MUSIG_MAIN_H
#define SECP521R1_MODULE_MUSIG_MAIN_H

#include <string.h>

#include "../../../include/secp521r1_musig.h"
#include "keyagg_impl.h"

/* The nonce parsers clear the output nonce before reading the input, which
 * breaks callers whose input buffer overlaps the output. Build the original
 * implementations under private names and expose wrappers that first copy
 * the input into a local buffer. */
static int secp521r1_musig_pubnonce_parse_noalias(const secp521r1_context *ctx, secp521r1_musig_pubnonce *nonce, const unsigned char *in132);
static int secp521r1_musig_aggnonce_parse_noalias(const secp521r1_context *ctx, secp521r1_musig_aggnonce *nonce, const unsigned char *in132);
#define secp521r1_musig_pubnonce_parse secp521r1_musig_pubnonce_parse_noalias
#define secp521r1_musig_aggnonce_parse secp521r1_musig_aggnonce_parse_noalias
#include "session_impl.h"
#undef secp521r1_musig_pubnonce_parse
#undef secp521r1_musig_aggnonce_parse

int secp521r1_musig_pubnonce_parse(const secp521r1_context *ctx, secp521r1_musig_pubnonce *nonce, const unsigned char *in132) {
    unsigned char buf[132];
    if (in132 == NULL) {
        return secp521r1_musig_pubnonce_parse_noalias(ctx, nonce, in132);
    }
    memcpy(buf, in132, sizeof(buf));
    return secp521r1_musig_pubnonce_parse_noalias(ctx, nonce, buf);
}

int secp521r1_musig_aggnonce_parse(const secp521r1_context *ctx, secp521r1_musig_aggnonce *nonce, const unsigned char *in132) {
    unsigned char buf[132];
    if (in132 == NULL) {
        return secp521r1_musig_aggnonce_parse_noalias(ctx, nonce, in132);
    }
    memcpy(buf, in132, sizeof(buf));
    return secp521r1_musig_aggnonce_parse_noalias(ctx, nonce, buf);
}

#endif /* SECP521R1_MODULE_MUSIG_MAIN_H */
