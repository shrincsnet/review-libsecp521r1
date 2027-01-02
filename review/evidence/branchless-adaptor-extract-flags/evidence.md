# Recorded evidence — Harden range-flag combination in secp521r1_adaptor_extract against Clang -Oz branching

Question: Should the range flags in secp521r1_adaptor_extract be combined through volatile ints and 1 ^ flag so Clang -Oz on i586 cannot emit a conditional jump?

## FND-400428 — Clang -Oz for i586 turns the range flags of secp521r1_adaptor_extract (line 309) into a conditional jump

- Severity: **low** · Reviews: 3
- Full record: [FND-400428](https://shrincs.review/findings/FND-400428/)

On 32-bit x86 without CMOV, Clang 18.1.3 at -Oz compiles (!ov1) & (!ov2) & (!is_zero) in secp521r1_adaptor_extract to a je on ov1|ov2, before ok is declassified. The i686 build uses CMOV and -O1 to -Os use SETcc. The jump separates out-of-range inputs from other rejected inputs.

### What is happening

Without CMOV the size optimiser turns the & chain into a jump: orl of the two range flags, then je. The flags come from p521_scalar_set_b66 on the two 66-byte scalar halves. The jump runs before the result is declassified, so the instruction path differs with the flags.

### Why it matters

Little. Accepted calls take one path. Among rejected calls, a local observer who can time or trace the call can tell an out-of-range scalar from a zero difference or a point mismatch, which the single return value hides. No bit of the extracted secret is exposed. The stated data-independent path is not met on this target, and ctime_tests cannot see it unless built for this target and level.
