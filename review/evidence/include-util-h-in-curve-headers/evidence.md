# Recorded evidence — Include util.h in generated curve headers and fail on unknown limb width

Question: Should the generated curve and exhaustive-group headers include util.h themselves and error out when no widemul setting is recognized, instead of silently picking the 32-bit constants?

## FND-342084 — p521_exhaustive_groups.h omits util.h; included first, a 64-bit exhaustive build gets wrong b and G

- Severity: **informational** · Reviews: 4
- Full record: [FND-342084](https://shrincs.review/findings/FND-342084/)

The generated exhaustive-test header picks its limb constants by SECP256K1_WIDEMUL_INT128 without including util.h, whose bare #else is the 32-bit set. Included first on a default 64-bit build, all three test orders compile with the project's flags into a wrong b and G, G off the curve.

### What is happening

The header does not include util.h. If a file includes it before util.h has run, it always takes the 32-bit
layout. On an ordinary 64-bit build that gives the wrong constants: the build only warns, and both the test
curve and its generator point come out wrong, the point not even lying on the curve.

### Why it matters

Only for test builds, and only for a file that includes this header first; none in the tree does, and the
existing tests pass. It is a trap for whoever adds a test file next. The same mistake was reported in another
generated header, and the fix proposed there does not cover this one.

## FND-340088 — curves/secp521r1.h omits util.h, breaking 21x25 builds and shrinking structs when included first

- Severity: **low** · Reviews: 2
- Full record: [FND-340088](https://shrincs.review/findings/FND-340088/)

p521/src/curves/secp521r1.h omits util.h and defaults to 9x58 constants when SECP256K1_WIDEMUL_INT64 is unset. Under -DUSE_FORCE_WIDEMUL_INT64, including it before ecmult_compute_table_impl.h breaks compilation, and before declaration headers silently shrinks p521_fe and p521_ge_storage.

### What is happening

This concerns libsecp521r1, not the SHRINCS scheme itself. Because `curves/secp521r1.h` omits `util.h` and defaults to the 9-limb branch whenever `SECP256K1_WIDEMUL_INT64` is undefined, including `curves/secp521r1.h` before `ecmult_compute_table_impl.h` under `-DUSE_FORCE_WIDEMUL_INT64` latches 9-limb constants under `P521_CURVE_SECP521R1_H` before `util.h` runs. Compilation then fails in `modinv32.h`, `modinv32_impl.h`, and `field_21x25_impl.h` with five undeclared `P521_MODINV32_*` errors plus 64-to-32-bit limb truncation. Worse, including `curves/secp521r1.h` before declaration headers (`ecmult_compute_table.h`, `group.h`, `field.h`, or `precomputed_ecmult.h`) compiles cleanly under `-Werror` while silently shrinking `p521_fe` to 36 bytes instead of 84 and `p521_ge_storage` to 72 bytes instead of 136.

### Why it matters

Yes, at low severity. Existing repository files include `util.h` first and mask the defect, so current builds are unaffected. Any new translation unit or caller including `curves/secp521r1.h` first on a 21x25 build either fails to compile or silently disagrees with `precomputed_ecmult.o` on struct sizes.
