# Recorded evidence — Build both fuzzers against the 21x25 field backend in CI

Question: Should CI run check-fuzz and fuzz-libfuzzer with USE_FORCE_WIDEMUL_INT64 so the 21x25 field backend is fuzzed too?

## FND-179905 — CI fuzzer steps compile only the 9x58 backend and never the 21x25 field backend

- Severity: **informational** · Reviews: 3
- Full record: [FND-179905](https://shrincs.review/findings/FND-179905/)

At PIN-EXT-ext-libsecp521r1, check_fuzz_exhaustive.sh steps 4-5 invoke make check-fuzz and fuzz-libfuzzer with default CFLAGS, so the standalone ASan/UBSan fuzzer and clang libFuzzer compile only the 9x58 backend; no pinned job builds fuzz_p521.c with USE_FORCE_WIDEMUL_INT64 for 21x25.

### What is happening

The two fuzzer steps, lines 30-32 and 34-36, do not pass the `-DUSE_FORCE_WIDEMUL_INT64` flag that the exhaustive steps pass, so `p521/Makefile` lines 138-148 build `fuzz_p521.c` with `CFLAGS` defaulting to `-O2`; on x86-64 `src/util.h` lines 326-329 selects the 9x58 field backend. No pinned CI job compiles the fuzz harness for the 21x25 backend, though the ASan/UBSan test job's i686 rows do exercise 21x25 outside the fuzzer.

### Why it matters

Somewhat, at informational severity. The 21x25 backend uses different limb widths, 18x30 SafeGCD and separate field-mul kernels; undefined-behaviour or out-of-bounds defects reached only through fuzz inputs would not be seen in that backend. No arithmetic or memory defect is claimed.
