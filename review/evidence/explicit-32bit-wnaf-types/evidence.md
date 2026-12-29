# Recorded evidence — Use explicit 32-bit types for wNAF and bit extraction, and static-assert int width

Question: Should wNAF digit handling and scalar bit extraction use fixed-width 32-bit types so that a 16-bit int with WINDOW_G > 16 cannot truncate or hit undefined shifts?

## FND-131237 — wNAF lookup narrows 32-bit digits to 16-bit int when WINDOW_G exceeds 16

- Severity: **low** · Reviews: 3
- Full record: [FND-131237](https://shrincs.review/findings/FND-131237/)

libsecp521r1 permits 16-bit int and WINDOW_G up to 24, widening wNAF storage to int32_t, yet consumers narrow digits into int n and shift 16-bit ints by >=16. At WINDOW_G=17, digit 65535 becomes -1 and selects -table[0] instead of table[32767].

### What is happening

The library allows a 16-bit int type and window sizes up to 24. When the window exceeds 16, the code widens the stored digit array to 32-bit signed integers, but every consumer still loads each digit into a plain int variable. On a 16-bit int target with window size 17, the positive digit 65535 narrows to -1, causing the lookup helper to return the negated first table entry instead of entry 32767. Related shifts and table-size calculations also overflow 16-bit int.

### Why it matters

On a permitted 16-bit int platform configured with a large window, scalar multiplication silently produces wrong elliptic-curve points or triggers undefined behavior. Because typical 32-bit and 64-bit builds are unaffected, practical risk is low, but the universal no-defect claim is false.

## FND-119533 — Unqualified table-size equality and no-overflow claim fails on 16-bit-int hosts

- Severity: **informational** · Reviews: 3
- Full record: [FND-119533](https://shrincs.review/findings/FND-119533/)

A merged null-result record unconditionally asserts that 1 << (window_g - 2) equals 1L << (window_g - 2) without signed overflow for all allowed windows 2..24 and fits in int. On 16-bit-int hosts allowed by src/assumptions.h, windows 17..24 trigger signed-shift UB and narrowing overflow.

### What is happening

This discrepancy is about a P-521 review record, not about SHRINCS itself. The record's unqualified equality and no-overflow claim silently assumes at least a 32-bit `int`. However, `src/assumptions.h` (lines 23-27) asserts only `CHAR_BIT == 8` and `UINT_MAX <= UINT32_MAX`, which permits 16-bit-int LP32 targets. On such targets, windows 17 through 24 make `1 << (window_g - 2)` signed-shift undefined behaviour and narrow `(int)ECMULT_TABLE_SIZE(WINDOW_G)` to `-32768` (window 17) or `0` (windows 18 through 24), breaking allocation, table writes, and generated array sizes.

### Why it matters

On standard 32-bit-int hosts and the default window 13, the equality holds. Leaving the record unqualified misstates the library's portability boundary and obscures a known 16-bit-int build defect for windows 17 through 24.

## FND-125990 — Split-G sign conclusion omits permitted 16-bit-int WINDOW_G=17 failures

- Severity: **informational** · Reviews: 2
- Full record: [FND-125990](https://shrincs.review/findings/FND-125990/)

Confirms MIS-002672 on GRV-083105: the unqualified split-G sign-handling conclusion omits permitted 16-bit-int WINDOW_G=17 builds, where get_bits_var truncates 0x10001 to 1 and wNAF shifts by 16 and 17 are undefined.

### What is happening

This is about the libsecp521r1 C library, not the SHRINCS scheme itself. The assumptions header allows 16-bit int, and the generator window may be 2 through 24. Bit extraction returns unsigned int, so a 17-bit window truncates on a 16-bit host. The recoder stores the window in int and shifts by the window width, which is undefined on 16-bit int at width 17. For reachable low half 65537 at window 17, a 32-bit host recodes to -65535 and +1, while 16-bit truncation yields +1 with leftover carry zero.

### Why it matters

On 32-bit and 64-bit hosts the earlier sign-handling chain still stands. On a permitted 16-bit-int build with generator window 17 or wider, the recoder can select the wrong generator multiple before table lookup, so an unqualified statement that nothing broke overstates the source.

## FND-131815 — wNAF overflow proof assumes 32-bit int though target permits 16-bit int

- Severity: **informational** · Reviews: 3
- Full record: [FND-131815](https://shrincs.review/findings/FND-131815/)

The wNAF no-overflow proof assumes 32-bit int, but pinned libsecp521r1 permits 16-bit int (src/assumptions.h:27) and WINDOW_G up to 24. On 16-bit builds, carry<<w overflows signed int at WINDOW_G>=15 and scalar_get_bits_var truncates at WINDOW_G>=17.

### What is happening

The library's compile-time checks only verify 8-bit bytes and that unsigned integers are at most 32 bits wide, leaving 16-bit integer targets permitted under C89. With a permitted non-default generator window of 15, shifting a carry bit left by 15 produces 32768, which exceeds the 16-bit signed integer maximum of 32767 and triggers undefined behavior. At window size 17 or larger, the scalar bit-extraction helper returns up to 24 bits through a 16-bit unsigned integer, silently truncating higher bits and corrupting the recoded scalar.

### Why it matters

Standard 32-bit integer platforms and the default window size of 13 are unaffected. However, on permitted 16-bit C89 builds configured with larger generator windows, arbitrary-input caller-supplied public-key tweaks can trigger undefined behavior or silent scalar corruption during point multiplication.

## FND-144412 — Unqualified boundary reconstruction claim misses 16-bit int WINDOW_G=17 UB

- Severity: **informational** · Reviews: 3
- Full record: [FND-144412](https://shrincs.review/findings/FND-144412/)

libsecp521r1 permits 16-bit int with ECMULT_WINDOW_SIZE=17, where p521_scalar_get_bits_limb32 truncates 17-bit windows to 16 bits and wNAF recoding triggers undefined shifts, breaking exact scalar reconstruction for 2^261-1 and falsifying the unqualified no-defect claim.

### What is happening

The library's platform checks allow 16-bit integers while its precomputed table configuration permits a window size of 17. In that permitted build, the bit-extraction helper returns a 16-bit unsigned integer, silently truncating 17-bit windows such as 131071 down to 65535. Additionally, the windowed non-adjacent form recoder stores its working word and carry in 16-bit signed integers, making shifts by 16 and 17 bits undefined behavior. For the boundary scalar 2^261-1, this truncation reconstructs the wrong value.

### Why it matters

Default 32-bit builds with window size 13 are unaffected, but any supported 16-bit integer build configured with window size 17 or larger suffers silent scalar corruption and undefined behavior during point multiplication.
