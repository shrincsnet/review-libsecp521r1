# Recorded evidence — Make the table_get index comparison branch-free across compilers

Question: Should p521_ecmult_const_table_get compute its index-equality flag through a barriered mask instead of a bare (int)(m == index), which avr-gcc and Clang PPC32 lower to secret-dependent branches?

## FND-174309 — AVR avr-gcc 14 lowers p521_ecmult_const_table_get scan to secret cp/cpc+breq branches on atmega2560

- Severity: **medium** · Reviews: 3
- Full record: [FND-174309](https://shrincs.review/findings/FND-174309/)

In libsecp521r1, avr-gcc 14.2.0 on hardware-MUL atmega2560 (-O1..-Os) lowers (int)(m == index) in p521_ecmult_const_table_get to secret cp/cpc+brne/breq branches, proving 16/16 unique live simavr traces, 16/16 exact index recovery, and 2-cycle (-O1) / 1-insn leaks vs 0 in cmov.

### What is happening

This finding is about `libsecp521r1` compiled with `avr-gcc` 14.2.0 even for AVR microcontrollers with hardware `MUL` (`atmega2560`). Because `m == index` is evaluated in C before reaching the `volatile int vflag` barrier inside `p521_fe_impl_cmov`, `avr-gcc` lowers that comparison at `-O1`, `-O2`, `-O3`, and `-Os` into an inline secret `cp`/`cpc` plus `brne` or `breq` branch with zero multiplications and zero 64-bit arithmetic.

### Why it matters

Yes. Every 5-bit window of a secret scalar multiplication executes this secret branch 15 times (1,575 times per `p521_ecmult_const` call). In live cycle-accurate `atmega2560` simulation of the unmodified code across all 16 secret indices, the branch direction recovers 16/16 exact indices with 16/16 distinct execution traces, a 1-instruction spread at all four optimization levels, and a 2-cycle timing leak at `-O1`, whereas `p521_fe_impl_cmov` produces one trace and zero spread.

## FND-146763 — Clang lowers p521_ecmult_const_table_get window scan to secret-dependent branches on 32-bit PowerPC

- Severity: **low** · Reviews: 3
- Full record: [FND-146763](https://shrincs.review/findings/FND-146763/)

Answers LEAD-auto-GRV-074437-2: removing volatile from negative (ecmult_const_impl.h:43) adds 0 branches on x86_64/AArch64 (GCC/Clang -O2/-O3), but unmodified code emits secret-dependent bc 12, 2 on (int)(m == index) at L52 under default Clang PPC32 -O2, -O3 (15 unrolled), and -Os.

### What is happening

Removing `volatile` from `negative` at line 43 adds zero branches on `x86_64` and `AArch64` under GCC 15.2.0 and Clang 21.1.8 (`-O2`, `-O3`), because `p521_fe_impl_cmov` keeps its own `volatile int vflag = flag;` (`p521/src/field_21x25_impl.h:264`, `p521/src/field_9x58_impl.h:341`). However, on the unmodified source, `(int)(m == index)` at line 52 is evaluated before `vflag`. Under default Clang 21.1.8 for 32-bit PowerPC without `isel`, line 52 lowers to `cmpw`/`cmpwi; li 1; bc 12, 2; li 0` at `-O2`, `-O3` (15 unrolled branches), and `-Os` (both `21x25` and `9x58` backends).

### Why it matters

Yes on 32-bit PowerPC Clang builds: `p521_ecmult_const` uses no scalar blinding and runs on secret scalars in Silent Payments shared-secret derivation (`p521/src/modules/silentpayments/main_impl.h:76`) and key tweaking (`p521/src/eckey_impl.h:135`). The branch executes 1,575 times per call across 105 windows, exposing all 420 unblinded magnitude bits of the recoded scalar to a local timing observer.
