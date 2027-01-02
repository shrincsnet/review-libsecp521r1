# Recorded evidence — Add value barriers to scalar subtract-borrow and cond_negate against xcore branch lowering

Question: Should p521_u64_subb and scalar cond_negate route borrow bits and the negate flag through volatile or barrier values to stop Clang xcore from emitting secret bt branches?

## FND-394451 — Zig 0.17.1 Clang 22.1.8 xcore lowers p521_u64_subb and cond_negate to 27 secret bt branches

- Severity: **low** · Reviews: 3
- Full record: [FND-394451](https://shrincs.review/findings/FND-394451/)

In libsecp521r1 at 5576d1da, zig cc (0.17.1, Clang 22.1.8) --target=xcore-freestanding-none lowers p521_u64_subb (p521/src/scalar_impl.h:65-68) and cond_negate (L543) to 27 forward bt branches across 5 secret routines at -O1/-O2/-O3 (2 at -Os/-Oz; 0 at -O0).

### What is happening

When compiled with Zig 0.17.1 and Clang 22.1.8 targeting XMOS XCore 32-bit freestanding code, optimizer passes turn those branchless borrow and flag expressions into twenty-seven forward conditional branch instructions across five secret-handling scalar routines at optimization levels one, two, and three, and two branches at size optimization levels. At optimization level zero, none of those routines contain a forward conditional branch, showing that code generation introduces them.

### Why it matters

All five routines process secret keys, signing nonces, or blinded scalars during key parsing, derivation, multiplication, and signing. On XCore processors, executed instruction count and fetch sequence depend directly on secret borrow bits and the negation flag, breaking the promised constant-time behavior. Because this affects a niche embedded target and needs timing or power observation rather than corrupting arithmetic results, severity is low.
