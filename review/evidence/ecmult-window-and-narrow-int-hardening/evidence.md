# Recorded evidence — Harden ecmult window macros and wNAF digit types for 16-bit int targets

Question: Should ecmult_impl.h parenthesize P521_WINDOW_A in its guards and use fixed-width 32-bit types for wNAF digits, so large WINDOW_G values do not hit UB or truncation on 16-bit int targets?

## FND-136878 — Unparenthesized P521_WINDOW_A checks allow a w=0 build via 1&2

- Severity: **informational** · Reviews: 3
- Full record: [FND-136878](https://shrincs.review/findings/FND-136878/)

Both compile-time bounds checks on P521_WINDOW_A/WINDOW_A in p521/src/ecmult_impl.h are unparenthesized. Passing -DP521_WINDOW_A='1&2' triggers C operator precedence to bypass both checks while evaluating to 0 at use sites, causing negative-shift UB and an infinite loop.

### What is happening

Neither the preprocessor range check nor the static assertion wraps the macro name in parentheses. Because C relational operators bind tighter than bitwise AND, defining the macro as the expression one bitwise-AND two causes the preprocessor guard to evaluate to false and the static assertion to evaluate to true. Both checks pass, yet every call site evaluates the macro to zero. In non-verification builds, passing zero into the windowed representation routine triggers a negative right shift and an infinite loop.

### Why it matters

exercising this requires a contrived compiler flag at build time, so it is not reachable from untrusted runtime input. However, it disproves the claim that the compile-time guards unconditionally enforce a minimum window width of two.

## FND-119923 — p521_ecmult_wnaf_g and table lookup hit signed-int shift UB at WINDOW_G 15..16 on 16-bit-int hosts

- Severity: **low** · Reviews: 3
- Full record: [FND-119923](https://shrincs.review/findings/FND-119923/)

On 32-bit int hosts P521_WNAF_G_MAX_W avoids shift UB, but src/assumptions.h permits 16-bit int. On 16-bit int builds, P521_DEFINE_ECMULT_WNAF evaluates int carry << w at WINDOW_G 15 (1<<15 overflow UB) and 16 (unconditional shift-by-width UB), and -DVERIFY table lookup shifts 1<<15 at WINDOW_G 16.

### What is happening

On 32-bit `int` hosts, `P521_WNAF_G_MAX_W` avoids signed shift undefined behavior (`1 << 24 < 2^31`). On permitted 16-bit `int` hosts, `P521_DEFINE_ECMULT_WNAF` (`p521/src/ecmult_impl.h`, lines 140, 151, 162) computes `word -= carry << w` in plain signed `int`. At `WINDOW_G = 15`, any odd window with `carry = 1` (such as scalar `0x4001`) evaluates signed `1 << 15`, overflowing `INT_MAX` (32767). At `WINDOW_G = 16`, `carry << 16` shifts by the type width on every nonzero scalar, and `p521_ecmult_table_get_ge_storage` (line 112) shifts signed `1 << 15` under `-DVERIFY`.

### Why it matters

This is low-severity C89/C99 undefined behavior reachable through `secp521r1_ec_pubkey_tweak_add` and Schnorr verification on non-default window 15 or 16 builds. Although wrapping compilers may still yield `-16383`, sanitizers reject it and optimizing compilers may miscompile it.

## FND-154726 — p521_ecmult, verify_antipa, and table_get_ge_storage narrow int32_t wNAF digits to int for WINDOW_G 17..24

- Severity: **low** · Reviews: 3
- Full record: [FND-154726](https://shrincs.review/findings/FND-154726/)

In libsecp521r1 (5576d1da), p521_wnaf_g_t widens to int32_t for WINDOW_G 17..24, yet p521_ecmult (L237), p521_ecmult_verify_antipa (L470), and p521_ecmult_table_get_ge_storage (L109) narrow digits into signed int n, truncating digits >32767 on 16-bit int targets permitted by src/assumptions.h:27.

### What is happening

Although the digit arrays widen to thirty-two-bit signed integers for windows seventeen through twenty-four, both scalar multiplication loops assign each generator digit into a plain signed integer variable before calling the precomputed-table lookup helper, which also takes a plain signed integer parameter. On sixteen-bit integer hosts, any digit whose magnitude exceeds thirty-two thousand seven hundred sixty-seven silently wraps to a negated sixteen-bit value, selecting the wrong precomputed table entry with the opposite sign and computing an incorrect curve point.

### Why it matters

Standard thirty-two-bit integer platforms and the default window size of thirteen are unaffected. On permitted sixteen-bit integer builds configured with wider generator windows, roughly half of all non-zero generator digits silently truncate, causing valid signature verifications to compute wrong points and fail.
