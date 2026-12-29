# Changes and sources — Add VERIFY bounds and regression tests for SafeGCD normalizers and Jacobi

The exact signed-limit bound of both normalizers is neither recorded nor tested. The Jacobi routine accepts limbs at or above 2^62 and returns a wrong symbol, and its iteration budget has no direct test. This PR adds comments, VERIFY checks and deterministic tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modinv32_impl.h` | Documented the zero-margin signed bound reached by the normalizer's carry loop. | [FND-299533](https://shrincs.review/findings/FND-299533/) |
| `p521/src/modinv64_impl.h` | Documented the carry-loop bound in the normalizer; the Jacobi function now asserts that every input limb is at most 2^62-1 and bounds eta per iteration. | [FND-299533](https://shrincs.review/findings/FND-299533/) · [FND-234311](https://shrincs.review/findings/FND-234311/) · [FND-288941](https://shrincs.review/findings/FND-288941/) |
| `p521/src/modinv64.h` | API comment now states that Jacobi input limbs must lie in [0, 2^62-1]. | [FND-234311](https://shrincs.review/findings/FND-234311/) |