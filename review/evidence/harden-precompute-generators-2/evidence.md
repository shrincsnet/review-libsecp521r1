# Recorded evidence — Make the table generators safe: explicit output path, error checks and overflow guards

Question: Can the precompute generators be changed so they cannot overwrite the wrong file, silently truncate output, or wrap allocation sizes?

## FND-120018 — precompute_ecmult_gen default path overwrites root secp256k1 table when run from repo root

- Severity: **low** · Reviews: 3
- Full record: [FND-120018](https://shrincs.review/findings/FND-120018/)

At p521/src/precompute_ecmult_gen.c:38, default out_path is 'src/precomputed_ecmult_gen.c' when argc <= 1. Because repo root has secp256k1's own src/precomputed_ecmult_gen.c (259,715 bytes), running with no args from repo root silently overwrites secp256k1's table with P-521 code.

### What is happening

This concerns the libsecp521r1 build-time table generator, not the SHRINCS scheme itself. Because this repository keeps both the original secp256k1 library under `src/` and the P-521 library under `p521/src/`, a tracked secp256k1 file already exists at repository-root `src/precomputed_ecmult_gen.c` (259,715 bytes), distinct from `p521/src/precomputed_ecmult_gen.c` (159,491 bytes). While `make -C p521 precompute` works because `make -C p521` changes the working directory to `p521/`, invoking `./p521/build/precompute_ecmult_gen` directly from the repository root with no arguments succeeds with exit status 0 and silently overwrites secp256k1's `src/precomputed_ecmult_gen.c` with P-521 table code, breaking the root secp256k1 build while leaving `p521/src/precomputed_ecmult_gen.c` stale. The sibling generator `p521/src/precompute_ecmult.c` line 51 has the exact same collision against root `src/precomputed_ecmult.c` (2,409,168 bytes).

### Why it matters

Yes, at low severity. An unexpected silent clobber of another curve's tracked precomputed table occurs with exit code 0 whenever a contributor or script runs the compiled P-521 generator directly from the repository root without passing an explicit output path.

## FND-142270 — precompute_ecmult_gen.c accepts EXHAUSTIVE_TEST_ORDER and overwrites production table with 2x2 test points

- Severity: **low** · Reviews: 3
- Full record: [FND-142270](https://shrincs.review/findings/FND-142270/)

p521/src/precompute_ecmult_gen.c lacks an #ifdef EXHAUSTIVE_TEST_ORDER #error guard, so compiling and running it with EXHAUSTIVE_TEST_ORDER={7,17,61} silently overwrites src/precomputed_ecmult_gen.c with 4 test-group points inside the production #else branch, which C11 compiles without error.

### What is happening

In `rbitcoin-org/libsecp521r1`, `p521/src/precompute_ecmult_gen.c` does not reject `EXHAUSTIVE_TEST_ORDER` at compile time. If the generator is compiled with `EXHAUSTIVE_TEST_ORDER` set to 7, 17, or 61 and executed, it silently overwrites `src/precomputed_ecmult_gen.c` with only 4 points from the small test group inside the production `#else` branch.

### Why it matters

A normal production build compiled afterward against that overwritten file declares an 11-by-32 array, and C accepts the smaller 2-by-2 initializer with zero errors or warnings under `-Wall -Wextra`, silently zero-filling the remaining 348 entries. Every generator multiplication then uses wrong points, and `p521_selftest` does not check the generator table.

## FND-121136 — p521/src/precompute_ecmult.c ignores fprintf and fclose failures before exit 0

- Severity: **low** · Reviews: 2
- Full record: [FND-121136](https://shrincs.review/findings/FND-121136/)

In p521/src/precompute_ecmult.c, main opens out_path directly with fopen(out_path, 'w') at line 66, ignores every fprintf return value (lines 30-47, 74-83) and fclose (line 85), and returns 0 unconditionally at line 88, allowing silent exit-0 truncation of precomputed_ecmult.c.

### What is happening

This finding is about `libsecp521r1`'s build-time table generator `p521/src/precompute_ecmult.c`, not the runtime library or the SHRINCS scheme. Opening `out_path` directly with `fopen(out_path, "w")` immediately truncates any existing table file in place before writing starts, and no `fprintf` return value, `ferror(fp)` status, or `fclose(fp)` return value is ever checked before `main()` returns `0`. If disk space runs out, an I/O error occurs, or flushing fails on close, `precompute_ecmult` exits with status `0` while leaving a truncated `precomputed_ecmult.c` on disk.

### Why it matters

For non-default `ECMULT_WINDOW_SIZE != 13` builds (`p521/Makefile`, lines 63-66) and `make precompute` (lines 86-93), `make` relies on `precompute_ecmult`'s exit status. Returning `0` on a write or close error hides the I/O failure and leaves a truncated source file in place, though a truncated C file fails later compilation rather than producing silent cryptographic corruption.

## FND-136054 — Default WINDOW_G wraps table allocation sizes on 16-bit size_t hosts

- Severity: **low** · Reviews: 3
- Full record: [FND-136054](https://shrincs.review/findings/FND-136054/)

On 16-bit-int/16-bit-size_t hosts, the default WINDOW_G=13 wraps two malloc products to 32,768 and 16,384 bytes. Both successful undersized allocations reach the 2,048-entry table build, which addresses up to 262,144 bytes beyond each block.

### What is happening

This finding is about libsecp521r1, not SHRINCS. On a target with 16-bit `int` and 16-bit `size_t`, those products wrap. The 9x58 table requests 32,768 bytes instead of 294,912, and the 21x25 table requests 16,384 instead of 278,528. If both allocations return non-null pointers, the generator still writes all 2,048 entries to each block.

### Why it matters

Both buffers are too small. The first out-of-bounds entry is index 227 on 9x58 and index 120 on 21x25, so the full table loop addresses up to 262,144 bytes beyond each allocation. Ordinary 32-bit hosts and the previously reported large-window narrowing case are separate.
