# Recorded evidence — Build 9x58 cmov and storage_cmov flag masks without a compare on the flag

Question: Should p521_fe_impl_cmov and p521_fe_storage_cmov in the 9x58 backend derive their masks with plain arithmetic, so 16- and 32-bit compilers have no compare on the flag to turn into a branch?

## FND-286274 — msp430-elf-gcc 9.3.1 lowers 9x58 p521_fe_impl_cmov flag mask to 10 secret branches

- Severity: **low** · Reviews: 3
- Full record: [FND-286274](https://shrincs.review/findings/FND-286274/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 on 16-bit MSP430 with -DUSE_FORCE_WIDEMUL_INT128_STRUCT compiles p521_fe_impl_cmov (field_9x58_impl.h:339-349) mask0/mask1 into 10 CMP.W JNE/JLO branches at -O1..-Os; the 21x25 default and other targets emit only the loop back-edge.

### What is happening

`msp430-elf-gcc` 9.3.1.11 on the 9x58 backend compiles the 64-bit mask preparation into ten conditional branches before the limb blend at -O1..-Os: `CMP.W #0, R10 { JNE .L2` on the volatile-reloaded flag (taken iff `vflag != 0`), `CMP.W #0, R15 { JNE .L3` on its sign word, and `JNE`/`JLO` borrow branches of the subtraction, each paired with `MOV.B #0/1` for the carry. The limb blend is branchless; only the fixed loop edge remains.

### Why it matters

It deviates from the constant-time claim on this build option and target; results are identical. The 21x25 default on the same compiler is branchless except its fixed loop edge (`BIT.W`/`SUBC.W`), and avr, sh-elf, gcc-13 and clang-18 emit at most the loop edge. Here `flag` is secret-derived: `p521/src/ecmult_gen_impl.h` L92 passes `(int)sign` from the scalar comb digit (L81), and `p521/src/ecmult_const_impl.h` L52-56 passes the secret table index and `negative`.

## FND-282925 — msp430-elf-gcc 9.3.1 branches 9x58 p521_fe_storage_cmov on the volatile vflag mask

- Severity: **low** · Reviews: 3
- Full record: [FND-282925](https://shrincs.review/findings/FND-282925/)

In libsecp521r1 at 5576d1da, msp430-elf-gcc 9.3.1.11 on 16-bit MSP430 with -DUSE_FORCE_WIDEMUL_INT128_STRUCT lowers p521_fe_storage_cmov (field_9x58_impl.h:359-370) to 11 conditional branches at -O1..-Os on the volatile flag passed as index == abs from ecmult_gen:87; the 21x25 backend is branchless.

### What is happening

Built with -DUSE_FORCE_WIDEMUL_INT128_STRUCT (src/util.h:315-318) for 16-bit MSP430, msp430-elf-gcc 9.3.1.11 lowers the 9x58 mask arithmetic to conditional branches on the volatile flag: 11 in p521_fe_storage_cmov at -O1, -O2 and -Os (10 at -O3), 22 in p521_ge_storage_cmov at -O1/-O2. The first is `CMP.W #0, R10 { JNE .L2` on the reloaded flag, taken exactly when `flag` is 1, i.e. when `index == abs`. The default 21x25 build on msp430 is branchless apart from loop latches.

### Why it matters

Yes, as a reduced security margin: the index loop is public, so the outcome reveals which index equals `abs`, i.e. up to log2(COMB_POINTS) bits of the secret per block. The point is unchanged. The 21x25 backend keeps the same volatile barrier and does not branch on the flag; x86-64, AVR and SH controls are branchless on the flag too. The 9x58 option is exposed unconditionally and CI-exercised.

## FND-288042 — or1k-elf-gcc 13.2.0 lowers the 9x58 p521_fe_impl_cmov volatile flag mask to two branches

- Severity: **low** · Reviews: 3
- Full record: [FND-288042](https://shrincs.review/findings/FND-288042/)

At libsecp521r1 5576d1da, or1k-elf-gcc 13.2.0 on 32-bit OpenRISC lowers the 9x58 p521_fe_impl_cmov (field_9x58_impl.h:339-349) uint64 mask to two l.sfne flag branches at -O1..-Os (plus a loop latch at -O1/-O2/-Os); the 21x25 build and AVR, SH, x86-64 gcc/clang stay branchless on flag.

### What is happening

On 32-bit OpenRISC the `uint64_t` mask arithmetic sign-extends the 32-bit `vflag` and extracts the carry of `vflag + ~0` from a register pair. or1k-elf-gcc 13.2.0 lowers this to two compare-and-branch instructions on the volatile-reloaded flag word (`l.sfne r25, r17` with `r17 = 0`, then `l.bnf` and `l.bf`) at -O1, -O2, -O3 and -Os, plus the loop latch at -O1/-O2/-Os. The 21x25 build and the AVR, SH, x86-64 gcc and clang controls show only a loop latch or no branch.

### Why it matters

The sign digit is secret-derived from the blinded scalar in `ecmult_gen_impl.h:82`. An observer of timing or power sees which flag branch is taken. The blended field element is numerically unchanged.

## FND-287390 — or1k-elf-gcc 13.2.0 lowers 9x58 p521_fe_storage_cmov flag mask to two l.bf branches

- Severity: **low** · Reviews: 4
- Full record: [FND-287390](https://shrincs.review/findings/FND-287390/)

In libsecp521r1 at 5576d1da, or1k-elf-gcc 13.2.0 with -DUSE_FORCE_WIDEMUL_INT128_STRUCT lowers the 9x58 p521_fe_storage_cmov volatile flag test to 2 l.bf/l.bnf branches at -O1..-Os (plus the loop latch at -O1/-O2/-Os); the 21x25 default and avr, sh, gcc-13 and clang-18 only loop edges or none.

### What is happening

On or1k-elf-gcc 13.2.0 with `-DUSE_FORCE_WIDEMUL_INT128_STRUCT` the volatile flag is tested by `l.sfne` against zero and materialised with `l.bnf` and `l.bf`, giving 2 branches on vflag at -O1..-Os plus the fixed 9-iteration loop latch (unrolled at -O3). The 21x25 default has only the loop latch; avr-gcc 7.3.0, sh-elf-gcc 13.2.0, gcc-13 and clang-18 have a loop latch or none.

### Why it matters

`p521_ge_storage_cmov` (`group_impl.h` L858-861) calls it twice with the same flag, and `ecmult_gen_impl.h` L87 calls it inside the COMB_POINTS loop with flag `index == abs` from secret comb bits (L81-82). Branch outcomes reveal whether the flag is zero, i.e. the selected table entry. The storage words are unchanged.
