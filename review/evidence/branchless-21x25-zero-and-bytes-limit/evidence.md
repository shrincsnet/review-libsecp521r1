# Recorded evidence — Make 21x25 is_zero and set_bytes_limit comparisons branchless

Question: Should the 21x25 p521_fe_impl_is_zero and p521_fe_impl_set_bytes_limit comparisons be rewritten as explicit mask arithmetic so or1k and avr compilers cannot lower them to secret-dependent branches?

## FND-293379 — or1k-elf-gcc 13.2.0 lowers 21x25 p521_fe_impl_set_bytes_limit compares to secret l.bf branches

- Severity: **low** · Reviews: 3
- Full record: [FND-293379](https://shrincs.review/findings/FND-293379/)

In libsecp521r1 at 5576d1da, or1k-elf-gcc 13.2.0 default 21x25 lowers p521_fe_impl_set_bytes_limit (field_21x25_impl.h:191-198) line 196 compares to 3 secret l.sfne/l.sfeq+l.bf branches at -O1..-Os (12 body branches at -O2; -mcmov l.cmov, loop only); gcc-13/clang-18 x86-64 setcc only.

### What is happening

or1k-elf-gcc 13.2.0 default flags compile the three tests at line 196 into l.sfne/l.sfeq compares each followed by l.bf at -O1, -O2, -O3 and -Os. At -O2 the body has 12 branches: 9 unpack loop tests on public counters and 3 secret compares on (a[0] >> 1) != 0, all == P521_FE_M and n[20] == P521_FE_TOPM; the final negation is an l.xori. With -mcmov the compares feed l.cmov and no secret branch remains. On x86-64, gcc 13.3 and clang 18 use sete/setne/setb with loop branches only.

### Why it matters

The function is the 66-byte canonical decoder the library checks for constant-time parsing. On this target the three sub-predicates are separately observable before ok is declassified; parsed values and the return value are unchanged. Callers pass public encodings, so this breaks the constant-time contract rather than leaking a present secret.

## FND-294986 — or1k-elf-gcc 13.2.0 branches on the 21x25 p521_fe_impl_is_zero limb-OR test

- Severity: **low** · Reviews: 2
- Full record: [FND-294986](https://shrincs.review/findings/FND-294986/)

In libsecp521r1 at 5576d1da, or1k-elf-gcc 13.2.0 default lowers p521_fe_impl_is_zero (field_21x25_impl.h:146-151) acc == 0 to a secret l.sfeq+l.bf at -O1/-O2/-O3/-Os (2 body branches: 1 public latch, 1 secret); -mcmov gives l.cmov; gcc-13/clang-18/sh/msp430 branchless, avr branches.

### What is happening

or1k-elf-gcc 13.2.0 default flags lower the acc == 0 return to a branch on the secret accumulator at -O1, -O2, -O3 and -Os. It has 2 conditional branches at every level: a public pointer loop latch (l.sfne r3, r21; l.bf .L2) and l.sfeq r17, r19; l.bf .L4 on r17, the 21-limb OR. With -mcmov that compare feeds l.cmov r11, r11, r0 and only the latch remains; -mhard-mul keeps 2. gcc-13 and clang-18 x86-64 use OR plus sete (0 branches); sh-elf and msp430 keep only the public latch; avr-gcc 7.3.0 branches.

### Why it matters

p521/README.md:65-71 lists the 21x25 field among the constant-time secret paths; the pin has constant_time_claim: true. The pinned 21x25 callers found (p521_impl.h:266 pubkey_load; field_21x25_impl.h:394 is_square_var after normalize_var) pass public or variable-time data, so the leak needs a secret-input caller. Values are unchanged; kept low.

## FND-295354 — avr-gcc 7.3.0 branches on the default 21x25 p521_fe_impl_is_zero limb OR

- Severity: **low** · Reviews: 2
- Full record: [FND-295354](https://shrincs.review/findings/FND-295354/)

In libsecp521r1 at 5576d1da, avr-gcc 7.3.0 atmega328p/atmega2560 lowers default 21x25 p521_fe_impl_is_zero (field_21x25_impl.h:146-151) acc == 0 to a secret breq at -O1/-O2/-O3/-Os (2 body branches: latch + secret); gcc-13/clang-18/sh/msp430 branchless there.

### What is happening

avr-gcc 7.3.0 lowers the acc == 0 return to a branch on the secret accumulator at -O1, -O2, -O3 and -Os on both devices. The wrapper has 2 conditional branches at every level: a public pointer loop latch (cp r30,r18; cpc r31,r19; brne .L2) and breq .L3 after or r20,r21; or r20,r22; or r20,r23 on r20, the 32-bit OR of all 21 limbs. gcc-13 and clang-18 x86-64 use OR plus sete with 0 branches; sh-elf and msp430 keep only the public latch (tst+movt and RPT/RRUX); or1k 13.2.0 also branches with l.sfeq+l.bf.

### Why it matters

p521/README.md:65-71 lists the 21x25 field among the constant-time secret paths and the pin carries constant_time_claim: true. The pinned 21x25 callers found (p521_impl.h:266 pubkey_load; field_21x25_impl.h:394 is_square_var after normalize_var) pass public or variable-time data, so the leak needs a secret-input caller. Values are unchanged; kept low.
