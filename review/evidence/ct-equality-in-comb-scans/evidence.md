# Recorded evidence — Use a branchless equality mask in the ecmult_gen and ecmult_const table scans

Question: Should the `index == abs` and `m == index` comparisons in the comb and const-table scans be replaced with a barrier-protected branchless mask so compilers cannot turn them into secret-dependent branches?

## FND-173549 — OpenRISC or1k-elf-gcc lowers p521_ecmult_gen and table_get scans to secret l.sfeq+l.bf branches

- Severity: **medium** · Reviews: 3
- Full record: [FND-173549](https://shrincs.review/findings/FND-173549/)

In libsecp521r1, or1k-elf-gcc 14.2.0 (-mhard-mul, -O1..-Oz) lowers pure 32-bit index == abs and m == index table-scan checks in p521_ecmult_gen and p521_ecmult_const_table_get to secret l.sfeq+l.bf branches. Live qemu-or1k traces recover all 16/16 and 88/88 digits vs 1/16 and 0 spread with -mcmov.

### What is happening

In libsecp521r1, while `p521_ecmult` itself is variable-time on public verification scalars, the constant-time secret table scans in `p521_ecmult_gen` and `p521_ecmult_const_table_get` evaluate unbarriered 32-bit equality predicates before the downstream `volatile int vflag` barrier in `p521_fe_storage_cmov` and `p521_fe_impl_cmov`. Under Debian `or1k-elf-gcc` 14.2.0 (`-mhard-mul`, `-O1` through `-Oz`), GCC lowers both comparisons to inline secret `l.sfeq` plus `l.bf` conditional branches.

### Why it matters

Yes. On default OpenRISC builds without `-mcmov`, every constant-time table lookup branches on the exact secret comb or window digit. Live `qemu-or1k` traces recover all 16 secret indices in `p521_ecmult_const_table_get` (plus a 1-to-2 instruction count difference) and all 88 five-bit comb magnitudes in `p521_ecmult_gen`, while `-mcmov` collapses both to one identical trace and zero instruction spread.

## FND-173690 — Renesas H8/300 h8300-hms-gcc lowers p521_ecmult_gen and table_get scans to secret cmp.l+bne branches

- Severity: **medium** · Reviews: 3
- Full record: [FND-173690](https://shrincs.review/findings/FND-173690/)

In libsecp521r1, h8300-hms-gcc 3.4.6 (-mh/-ms -mint32, -O1..-Os) lowers pure 32-bit index == abs and m == index table-scan checks in p521_ecmult_gen and p521_ecmult_const_table_get to secret cmp.l+bne branches, recovering 16/16 indices and leaking 2 insns vs 0 in p521_fe_impl_cmov.

### What is happening

In libsecp521r1, while `p521_ecmult_table_apply_zinv` leaves weakly reduced magnitude-1 affine coordinates in `pre[]`, the constant-time secret table scans in `p521_ecmult_const_table_get` and `p521_ecmult_gen` evaluate unbarriered 32-bit `==` tests upstream of `volatile int vflag` in `p521_fe_impl_cmov` and `p521_fe_storage_cmov`. Under Debian `h8300-hms-gcc` 3.4.6 (`-mh -mint32` at `-O1` through `-Os`, and `-ms -mint32 -O2`), GCC lowers both comparisons to inline secret `cmp.l` plus `bne` branches.

### Why it matters

Yes. Every constant-time table lookup branches on the exact secret window or comb digit. Executing the compiled H8/300H and H8S assembly for `p521_ecmult_const_table_get` recovers all 16 secret indices from the branch trace and leaks 2 retired instructions between index zero and nonzero indices, while `p521_fe_impl_cmov` produces one identical trace and zero spread.

## FND-146451 — Clang lowers p521_ecmult_gen comb scan equality to a secret-dependent branch on 32-bit PowerPC

- Severity: **low** · Reviews: 3
- Full record: [FND-146451](https://shrincs.review/findings/FND-146451/)

Answers LEAD-auto-GRV-073895-2: GCC/Clang keep p521_ecmult_gen (ecmult_gen_impl.h:86-88) branchless on x86_64 and AArch64, but Clang 21.1.8 on 32-bit PowerPC without isel (-Os on both 21x25 and 9x58 backends, and -mcpu=7400 -O2/-Os) lowers index == abs at L87 to bc 12, 2 before volatile vflag.

### What is happening

GCC 15.2.0 and Clang 21.1.8 keep this 32-entry scan branchless on `x86_64` and `AArch64` (`-O2`, `-O3`, `-Os`). However, `volatile int vflag = flag;` (`p521/src/field_21x25_impl.h:314`, `p521/src/field_9x58_impl.h:361`) executes after the caller evaluates `index == abs`. On 32-bit PowerPC without `isel`, Clang 21.1.8 lowers `index == abs` at `p521/src/ecmult_gen_impl.h:87` to `cmpw; li 1; bc 12, 2; li 0` at default `-Os` (both `21x25` and `9x58` backends) and at `-O2`/`-Os` on `-mcpu=7400`.

### Why it matters

Yes on affected 32-bit PowerPC Clang builds: `p521_ecmult_gen` runs on secret nonces and keys across 9 production callers (Schnorr signing, adaptor pre-signing/extraction, key creation/tweaking, HD, Silent Payments, and blinding). The branch executes 2,816 times per call, branching only when `index == abs` and exposing all 88 5-bit comb magnitudes (440/528 recoded scalar bits) to a local timing observer.

## FND-154601 — Clang 19 lowers p521_ecmult_gen and p521_ecmult_const_table_get scans to secret branches on SPARC V8

- Severity: **low** · Reviews: 3
- Full record: [FND-154601](https://shrincs.review/findings/FND-154601/)

Under Debian Clang 19.1.7 targeting 32-bit SPARC V8 (--target=sparc-unknown-none-elf), all six -O2/-O3/-Os builds across both 21x25 and 9x58 backends lower index == abs (ecmult_gen_impl.h:87) and m == index (ecmult_const_impl.h:52) to secret-dependent cmp/be branches before volatile vflag.

### What is happening

Because both table scans evaluate the C equality comparison against the secret table index before entering the conditional-move helper, the volatile barrier sits strictly after boolean materialization. Under Clang nineteen targeting thirty-two-bit SPARC version eight across all standard optimization levels and both field representations, the compiler lowers that equality comparison into a compare-and-branch instruction that branches directly on the secret table index on every lookup.

### Why it matters

In generator multiplication, this branch executes on every table entry across all eighty-eight comb groups during signing and key generation, exposing the blinded recoded scalar digits to a local timing or branch-predictor observer. In arbitrary-point constant-time multiplication, which applies no scalar blinding, the branch executes across all one hundred five windows during key exchange and silent-payment derivation, directly exposing the secret window magnitudes.
