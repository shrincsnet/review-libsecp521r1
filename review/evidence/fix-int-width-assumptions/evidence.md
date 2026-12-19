# Recorded evidence — Use fixed-width and size_t types where 16-bit int breaks HD index and table sizes

Question: Should the HD derivation index be uint32_t, and should the ecmult table-size computations use size_t, so behavior is correct on the 16-bit int targets that src/assumptions.h still permits?

## FND-116375 — secp521r1_hd_derive_priv and derive_pub use unsigned int index, truncating hardened bit on 16-bit int

- Severity: **low** · Reviews: 2
- Full record: [FND-116375](https://shrincs.review/findings/FND-116375/)

In libsecp521r1, SECP521R1_HD_HARDENED_BIT is 0x80000000UL, yet hd_derive_priv and hd_derive_pub take unsigned int index while assumptions.h only checks UINT_MAX <= UINT32_MAX. On 16-bit int targets, bit 31 truncates to 0, routing derive_priv to hd/normal and making derive_pub return 1.

### What is happening

This finding is about `libsecp521r1`, not SHRINCS itself. Both `secp521r1_hd_derive_priv` and `secp521r1_hd_derive_pub` declare `unsigned int index` instead of `uint32_t`, contradicting `SECP521R1_HD_HARDENED_BIT` (`0x80000000UL`) and sibling header `p521/include/secp521r1_silentpayments.h` (line 143, which uses `uint32_t`). On a 16-bit `unsigned int` target, passing `SECP521R1_HD_HARDENED_BIT | 7U` silently reduces `index` modulo 65536 to `7`. Consequently, `(index & 0x80000000U) != 0` is always false: `secp521r1_hd_derive_pub` accepts hardened indices and returns 1 with a normal child key, `secp521r1_hd_derive_priv` takes the normal derivation branch instead of the hardened branch and returns 1, and normal indices above 65535 silently wrap modulo 65536.

### Why it matters

On standard 32-bit and 64-bit platforms where `unsigned int` is 32 bits, behaviour is unaffected. On 16-bit `unsigned int` embedded targets allowed by `src/assumptions.h`, hardened child isolation and public-derivation rejection silently fail open without any compile-time check.

## FND-116708 — p521_ecmult_compute_table and precompute_ecmult narrow table_size to int, breaking WINDOW_G 17..24

- Severity: **low** · Reviews: 3
- Full record: [FND-116708](https://shrincs.review/findings/FND-116708/)

In libsecp521r1, precomputed_ecmult.h allows WINDOW_G up to 24, yet ecmult_compute_table_impl.h computes int table_size = 1 << (window_g - 2) and precompute_ecmult.c narrows ECMULT_TABLE_SIZE to int. On 16-bit int hosts permitted by assumptions.h, WINDOW_G 17..24 causes shift UB and overflows.

### What is happening

This finding concerns `libsecp521r1`, not SHRINCS itself. Unlike upstream `src/ecmult_compute_table_impl.h`, lines 19 and 27, and `src/precompute_ecmult.c`, lines 23, 44, and 45—which size and index tables with `size_t`—`p521/src/ecmult_compute_table_impl.h`, lines 20 and 21, computes `int table_size = 1 << (window_g - 2)`, and `p521/src/precompute_ecmult.c`, lines 37, 38, and 53, casts `ECMULT_TABLE_SIZE(WINDOW_G)` to `int` and passes `int size` to `print_table`. On a sixteen-bit `int` host, every permitted `ECMULT_WINDOW_SIZE` from 17 to 24 overflows sixteen-bit signed `int`, triggering undefined left-shift behaviour and negative or zero allocation sizes.

### Why it matters

Standard thirty-two-bit-`int` hosts and default `WINDOW_G = 13` are unaffected. On a sixteen-bit `int` host with thirty-two-bit `size_t` using a large window (17 to 24), `precompute_ecmult` aborts with a wrapped `malloc` at window 17, or at windows 18 to 24 hits undefined shift behaviour, writes `table[0]` past a zero-byte allocation, and emits zero-length arrays.
