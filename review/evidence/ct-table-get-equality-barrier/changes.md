# Changes and sources — Make the table_get index comparison branch-free across compilers

Compiled output from avr-gcc 14 on atmega2560 and from Clang on 32-bit PowerPC turns the equality in the window scan into cp/breq or bc branches on secret data. Add a small constant-time equality helper that derives a mask from m ^ index behind a compiler barrier, and use it in the scan.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/ecmult_const_impl.h` | Add a barriered, arithmetic-only index equality helper and use it in the table scan instead of a bare `m == index`, which some compilers lower to secret-dependent branches. | [FND-174309](https://shrincs.review/findings/FND-174309/) · [FND-146763](https://shrincs.review/findings/FND-146763/) |