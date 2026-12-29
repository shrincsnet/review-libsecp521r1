# Changes and sources — Zeroize remaining secret locals in modinv32/modinv64 constant-time inversion

normalize_30, normalize_62 and the top-level modinv32/modinv64 inversion functions leave input-dependent locals (cond_add, vcond_negate, cond_negate, zeta) uncleared. Clear them with a mechanism the compiler cannot elide, such as volatile or secp256k1_memclear_explicit. A plain assignment of zero to a non-volatile local is removed at -O2/-O3.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modinv32_impl.h` | Zero the volatile sign masks and wipe the non-volatile cond_negate through the explicit clear helper in normalize_30, and wipe zeta in the constant-time inversion. | [FND-205414](https://shrincs.review/findings/FND-205414/) · [FND-122391](https://shrincs.review/findings/FND-122391/) |
| `p521/src/modinv64_impl.h` | Zero the volatile sign masks and wipe cond_negate with the explicit clear helper (which the compiler cannot elide) in normalize_62, and wipe zeta in the constant-time inversion. | [FND-180204](https://shrincs.review/findings/FND-180204/) · [FND-122391](https://shrincs.review/findings/FND-122391/) |