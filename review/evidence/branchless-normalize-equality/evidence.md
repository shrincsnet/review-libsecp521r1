# Recorded evidence — Make p521_fe_impl_normalize's modulus test branch-free on 9x58

Question: Should the equality test at field_9x58_impl.h:64 in p521_fe_impl_normalize be written arithmetically so m68k GCC cannot lower it to branches on secret limbs?

## FND-394166 — m68k-linux-gnu-gcc 13.3.0 lowers 9x58 p521_fe_impl_normalize equality to secret branches

- Severity: **low** · Reviews: 3
- Full record: [FND-394166](https://shrincs.review/findings/FND-394166/)

At libsecp521r1 5576d1da, secret-derived points reach p521_fe_impl_normalize (field_9x58_impl.h:64) in adaptor extraction and silent-payments shared secrets; m68k gcc 13.3.0 runs it in 329-331 instructions by input class. is_zero and set_bytes_limit see only public data.

### What is happening

Secret-derived points reach that line: adaptor extraction normalizes the point of the extracted secret, and silent payments normalize both coordinates of the shared-secret point. With the 9x58 field forced, m68k gcc compiles each 64-bit test with a branch past the low-word compare, running 329 to 331 instructions by input class.

### Why it matters

Only on an m68k build that forces the 9x58 field; the default there is the 21x25 field. The extra instruction needs a high word to match the mask's, about once in 2^25 random calls. That is a loss of constant-time margin, not a shown route to a key.
