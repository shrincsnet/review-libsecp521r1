# Recorded evidence — Test ecmult_gen blinding behavior and guard context rebuilds

Question: Should tests pin the blinding transcript, chained re-randomization and mismatched offsets, and should building an already-built context be asserted against and documented?

## FND-121768 — No test covers chained ecmult_gen re-blinding, NULL reset, or edge-scalar invariance

- Severity: **informational** · Reviews: 3
- Full record: [FND-121768](https://shrincs.review/findings/FND-121768/)

Every test calling secp521r1_context_randomize (test_verify.c:1088, ctime_tests.c:166, tests_exhaustive_order_impl.h:384, test_link.c:50) calls it only once with a non-NULL seed on a fresh context. Chained re-blinding, NULL reset after blinding, and edge-scalar invariance are never tested.

### What is happening

This is a test-coverage gap in `libsecp521r1`. Every test that calls `secp521r1_context_randomize` (`p521/src/test_verify.c`, line 1088; `p521/src/ctime_tests.c`, line 166; `p521/src/tests_exhaustive_order_impl.h`, line 384; `p521/src/test_link.c`, line 50) calls it exactly once with a non-NULL seed on a freshly created unblinded context. No test performs chained re-blinding on an already-blinded context, calls `secp521r1_context_randomize(ctx, NULL)` to reset blinding, or compares edge-scalar outputs (`1`, `n - 1`) across unblinded, re-blinded, and reset states.

### Why it matters

The production blinding algebra preserves `d * G` across chained calls and resets, so there is no runtime flaw today. However, because `p521_ecmult_gen_blind` is never tested when starting from a blinded `proj_blind != 1` / `ge_offset != G` state or when reset via `NULL`, a regression corrupting chained offset composition or reset state would pass every test undetected.

## FND-154701 — Raw p521/gen_blind/1 SHAKE256 blinding transcript is unpinned by any test vector or reference model

- Severity: **informational** · Reviews: 3
- Full record: [FND-154701](https://shrincs.review/findings/FND-154701/)

In rbitcoin-org/libsecp521r1, p521_ecmult_gen_blind (ecmult_gen_impl.h L125-146) hashes raw unframed 'p521/gen_blind/1' || keydata(66B) || seed32(32B) via SHAKE256 into 132 bytes, but no test in test_verify.c, tests.c, shake256.txt, or reference.py pins this transcript or its 132-byte output.

### What is happening

This finding is about `libsecp521r1`'s blinding-transcript test coverage rather than SHRINCS itself. No shipped test vector or reference model pins this raw `"p521/gen_blind/1"` transcript or its 132-byte output. Across `test_verify.c`, `tests.c`, `reference.py`, and `shake256.txt`, the string `gen_blind` never appears; `test_verify.c` calls `secp521r1_context_randomize(ctx, seed32)` once at line 1088 checking only `== 1`, and `tests.c` never calls it at all.

### Why it matters

A regression that drops `seed32` absorption, mis-sizes `keydata`, or corrupts the 132-byte squeeze in `p521_ecmult_gen_blind` (weakening generator blinding) would pass every shipped test undetected.

## FND-177550 — Tests never build a mismatched ecmult_gen blinding context

- Severity: **informational** · Reviews: 4
- Full record: [FND-177550](https://shrincs.review/findings/FND-177550/)

All pinned test suites use healthy contexts: tests.c runs field/scalar/group tests only, ctime_tests randomizes before signing, tests_exhaustive, fuzz and test_verify never desynchronise scalar_offset/ge_offset, so the closing check's failure branch is untested.

### What is happening

The offset invariant is established by the writer but not checked at use time. The closing self-verification is what turns a desynchronised context into a refusal, and no test constructs a mismatched context or asserts that signing fails. Every test uses a healthy context: tests.c runs field, scalar and group tests only; ctime_tests.c randomizes before signing; tests_exhaustive.c, the fuzzer and test_verify.c never modify the offsets.

### Why it matters

Informational: a coverage gap in the tests, not a runtime defect. Production contexts are built and re-blinded through one path that keeps the offsets consistent, so the gap costs regression protection only.

## FND-145407 — Every path that reads the built flag honours it; the one that writes it ignores it, and says so nowhere

- Severity: **informational** · Reviews: 4
- Full record: [FND-145407](https://shrincs.review/findings/FND-145407/)

No public path rebuilds a built context except a second preallocated create on the same buffer, which nothing prevents. Randomisation and eight module entry points gate on the flag and destruction clears it, so the build only ever sees a cleared context in an order written down nowhere.

### What is happening

Only one can, and it is the one that hands over a raw buffer.

The build has a single caller: the entry that takes a caller-supplied buffer, installs the callbacks,
builds and returns. Cloning assigns the whole structure by value and calls neither the build nor the
blinding routine. Randomisation tests the flag and then calls the blinding routine. Destruction
clears the flag and the blinding fields. So in the sanctioned order the build only ever runs on a
cleared context.

Aim that entry at a buffer that still holds a live context, though, and it builds again.

### Why it matters

Not in the sanctioned order. The order itself is written down nowhere.
