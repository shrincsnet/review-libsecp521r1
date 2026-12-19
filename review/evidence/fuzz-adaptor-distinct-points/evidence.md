# Recorded evidence — Fuzz adaptor preverify with an independent adaptor point

Question: Should fuzz case 2 parse a second, independent public key so secp521r1_adaptor_preverify is exercised with P != T and P + T == O, instead of passing the same key as both points?

## FND-116107 — Fuzz case 2 passes the parsed public key as both adaptor preverify points

- Severity: **informational** · Reviews: 3
- Full record: [FND-116107](https://shrincs.review/findings/FND-116107/)

p521/fuzz/fuzz_p521.c lines 123-134 parse one 66-byte packed66 key and call secp521r1_adaptor_preverify(..., &pk, &pk) at line 129, so case 2 exercises only P == T and never P != T or P + T == O; no valid full-curve presignature test covers those cancellation pairs.

### What is happening

This finding concerns rbitcoin-org/libsecp521r1, not SHRINCS itself. Line 129 passes &pk as both pubkey and adaptor_point. Case 2 parses no second point, so every pair has P == T. The fuzzer never supplies P != T, never produces P + T == O (with P == T, P + T = 2P is not the identity), and never supplies an independently encoded adaptor point.

### Why it matters

Case 2 is presented as fuzzing adaptor preverify on arbitrary bytes, yet its only call reduces the two-point input to one repeated key; ASan/UBSan coverage misses distinct and cancelling points. Deterministic full-curve tests (p521/src/test_verify.c, lines 245-274 and 432-459) use distinct, non-cancelling points. Small-order exhaustive tests (p521/src/tests_exhaustive_order_impl.h, lines 341-365) include P + T == O pairs, but no full-curve test builds a valid presignature with P == T or P + T == O. The library handles these pairs correctly.
