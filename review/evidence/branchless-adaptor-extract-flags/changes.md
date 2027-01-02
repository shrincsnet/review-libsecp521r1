# Changes and sources — Harden range-flag combination in secp521r1_adaptor_extract against Clang -Oz branching

On 32-bit x86 without CMOV, Clang 18 at -Oz compiles (!ov1) & (!ov2) & (!is_zero) into a jump on ov1|ov2 before ok is declassified. Routing the flags through volatile ints and combining them with 1 ^ flag removes the branch, following the remedy already used for this line on other targets.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/schnorrsig/main_impl.h` | Combine the range and zero flags in secp521r1_adaptor_extract via volatile ints and (1 ^ flag) with bitwise AND so Clang -Oz on i586 cannot emit a conditional jump; the computed value is unchanged. | [FND-400428](https://shrincs.review/findings/FND-400428/) |