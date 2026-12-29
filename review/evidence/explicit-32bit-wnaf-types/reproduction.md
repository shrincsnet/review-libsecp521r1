# Reproduction — Use explicit 32-bit types for wNAF and bit extraction, and static-assert int width

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/precomputed_ecmult.h`

## Cited source locations

- `src/assumptions.h:44-47` (`assumptions.h`) — FND-131237
- `p521/src/ecmult_impl.h:127` (`ecmult_impl.h`) — FND-131237
- `p521/src/ecmult_compute_table_impl.h:21` (`ecmult_compute_table_impl.h`) — FND-131237
- `p521/src/precomputed_ecmult.h:20-24` (`precomputed_ecmult.h`) — FND-131237
- `src/assumptions.h:22-47` (`STATIC_ASSERT(CHAR_BIT == 8), STATIC_ASSERT(UINT_MAX <= UINT32_MAX)`) — FND-119533
- `p521/src/precomputed_ecmult.h:17-25` (`ECMULT_WINDOW_SIZE, ECMULT_TABLE_SIZE`) — FND-119533
- `p521/src/ecmult_compute_table_impl.h:16-35` (`p521_ecmult_compute_table`) — FND-119533
- `p521/src/precompute_ecmult.c:37-83` (`print_table, main`) — FND-119533
- `src/assumptions.h:22-27` (`STATIC_ASSERT(CHAR_BIT == 8) and STATIC_ASSERT(UINT_MAX <= UINT32_MAX)`) — FND-125990
- `p521/src/precomputed_ecmult.h:17-40` (`ECMULT_WINDOW_SIZE default 13, range 2..24, WINDOW_G mapping`) — FND-125990
- `p521/src/scalar.h:17-29` (`p521_scalar uint64_t limbs; get_bits_limb32 and get_bits_var return unsigned int`) — FND-125990
- `p521/src/scalar_impl.h:155-174` (`p521_scalar_get_bits_limb32 narrowing cast at line 169`) — FND-125990
- `p521/src/ecmult_impl.h:109-174` (`table accessor, p521_wnaf_g_t, P521_DEFINE_ECMULT_WNAF word/carry shifts`) — FND-125990
- `p521/src/ecmult_impl.h:216-256` (`p521_ecmult split-G consumer`) — FND-125990
- `p521/src/scalar_impl.h:589-612` (`p521_scalar_split_g`) — FND-125990
- `p521/README.md:72-100` (`strict C89 claim and 32-bit/64-bit field backends, no 16-bit int exclusion`) — FND-125990
- `p521/src/ecmult_impl.h:460-487` (`p521_ecmult_verify_antipa split-G consumer`) — FND-125990
- `p521/src/curves/secp521r1.h:66-69` (`P521_SC_SPLIT_G 261, P521_WNAF_HALF_LEN 265`) — FND-125990
- `src/assumptions.h:27` (`assumptions.h`) — FND-131815
- `p521/src/precomputed_ecmult.h:20` (`precomputed_ecmult.h`) — FND-131815
- `p521/src/ecmult_impl.h:162` (`ecmult_impl.h`) — FND-131815
- `p521/src/scalar_impl.h:169` (`scalar_impl.h`) — FND-131815
- `src/assumptions.h:23-27` (`assumptions.h`) — FND-144412
- `p521/src/precomputed_ecmult.h:20-24` (`precomputed_ecmult.h`) — FND-144412
- `p521/src/scalar_impl.h:155-174` (`scalar_impl.h`) — FND-144412
- `p521/src/ecmult_impl.h:161-162` (`ecmult_impl.h`) — FND-144412

## Suggested fix for FND-131237

Use explicit 32-bit signed integer types for wNAF digit consumers, generator shift arithmetic, and table-size bounds, or document and statically enforce a 32-bit minimum int width.

## Suggested fix for FND-119533

Qualify the record's formula-equality, no-overflow, and capacity-matching conclusion to require at least a 32-bit `int` host (or windows 2 through 16 on 16-bit `int`), and cross-reference the 16-bit-int narrowing defect.

## Suggested fix for FND-125990

Qualify the earlier conclusion to hosts whose int is at least as wide as the generator window, or require that width in the assumptions header. Bit extraction should return a 32-bit unsigned integer.

## Suggested fix for FND-131815

Add a compile-time assertion requiring at least 32-bit integers, or restrict the allowed generator window size on 16-bit targets, and qualify the proof to explicitly state its 32-bit host assumption.

## Suggested fix for FND-144412

Use explicit 32-bit integer types for bit extraction and recoder state, or enforce at compile time that integer width exceeds the configured window size.
