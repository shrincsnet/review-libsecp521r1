# Recorded evidence — Compute the p521_scalar_cond_negate sign without a comparison

Question: Should p521_scalar_cond_negate return `1 - 2 * flag` so gcc cannot compile it into a branch at -O0, -Og and -Os?

## FND-119695 — gcc at -O0, -Og and -Os compiles the sign returned by p521_scalar_cond_negate into a jump on its flag

- Severity: **low** · Reviews: 2
- Full record: [FND-119695](https://shrincs.review/findings/FND-119695/)

p521_scalar_cond_negate returns 2 * (flag == 0) - 1. gcc 14.2 compiles that into a conditional jump on flag at -O0, -Og and -Os. The library's own make check-ctime then fails at -O0 and -Og with 3 Valgrind reports. The scalar selection itself is branch-free at every level tried.

### What is happening

This is about the libsecp521r1 C library, not SHRINCS itself. The function selects the scalar
without a jump, but line 543 computes the returned value by comparing the flag with zero. gcc
turns that into a conditional jump on the flag at -O0, -Og and -Os. At -O0 and -Og the jump
runs on every call and make check-ctime fails with three Valgrind reports. At -Os the jump is
compiled in, but both callers in the library discard the value, so it never runs.

### Why it matters

Very little today. The only callers are the test and the last step of ECDSA signing; Schnorr
signing never calls it. Builds at -O1 to -O3 and clang
builds have no such jump. What is wrong: a shipped check fails for two ordinary gcc
settings, and the first caller to use the returned sign in a size-optimised build would
run a jump on a secret flag. The parent library behaves the same.

## FND-120127 — p521_scalar_cond_negate jumps on its flag in gcc -O0 and -Og builds, so make check-ctime fails there

- Severity: **low** · Reviews: 3
- Full record: [FND-120127](https://shrincs.review/findings/FND-120127/)

In libsecp521r1, gcc 14.2 at -O0 or -Og compiles the return expression of p521_scalar_cond_negate to a conditional jump on flag. The library's own Valgrind harness then reports three secret-dependent jumps and make check-ctime exits with an error; -O1 and above and clang are clean.

### What is happening

This is about the libsecp521r1 P-521 library, not the SHRINCS scheme. Built with gcc 14.2 at `-O0` or `-Og`,
that return expression becomes a compare and a conditional jump on `flag`. `ctime_tests.c` passes a `flag` taken
from bytes it marks as secret (line 102), and ECDSA signing passes whether `s` is high, so Valgrind reports the
jump and `make check-ctime` fails with three reports. At `-O1` and above, and with clang, there is no report.

### Why it matters

Little. The jump reveals one bit per call: in ECDSA signing, whether `s` was negated. No other secret-dependent
jump shows up in these builds. But the documented check does not pass for unoptimised or debug builds, and
nothing in the build files rules those out.
