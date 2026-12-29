# Reproduction — Add VERIFY bounds and regression tests for SafeGCD normalizers and Jacobi

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/modinv32_impl.h`
- `p521/src/modinv64.h`
- `p521/src/modinv64_impl.h`

## Cited source locations

- `p521/src/modinv32_impl.h:59-105` — FND-299533
- `p521/src/modinv64_impl.h:84-134` — FND-299533
- `p521/src/curves/secp521r1.h:23-56` — FND-299533
- `p521/src/tests.c:50-99` — FND-299533
- `p521/src/tests.c:190-239` — FND-299533
- `p521/src/tests.c:366-405` — FND-299533
- `p521/doc/safegcd_p521.md:1-16` — FND-299533
- `p521/tools/verify_safegcd_bound.py:320-385` — FND-299533
- `p521/tools/gen_curve.py:40-96` — FND-299533
- `p521/src/modinv64_impl.h:622-685` (`p521_jacobi64_maybe_var`) — FND-234311
- `p521/src/modinv64.h:44-47` (`p521_jacobi64_maybe_var`) — FND-234311
- `p521/src/field_9x58_impl.h:372-384` (`p521_fe_to_signed62`) — FND-234311
- `p521/src/field_9x58_impl.h:426-441` (`p521_fe_impl_is_square_var`) — FND-234311
- `p521/src/modinv64_impl.h:236-237` — FND-288941
- `p521/src/modinv64_impl.h:287-354` — FND-288941
- `p521/src/modinv64_impl.h:612-619` — FND-288941
- `p521/src/modinv64_impl.h:622-647` — FND-288941
- `p521/src/modinv64_impl.h:660-682` — FND-288941
- `p521/src/tests.c:18` — FND-288941
- `p521/src/tests.c:93-98` — FND-288941
- `p521/src/tests.c:126-131` — FND-288941
- `p521/src/tests.c:164-210` — FND-288941
- `p521/src/tests.c:495-502` — FND-288941
- `p521/src/tests.c:648-660` — FND-288941
- `p521/src/field_9x58_impl.h:426-440` — FND-288941
- `p521/src/field_impl.h:13-16` — FND-288941
- `p521/src/field_impl.h:327-333` — FND-288941
- `p521/src/curves/secp521r1.h:5` — FND-288941
- `p521/src/curves/secp521r1.h:52-56` — FND-288941
- `src/util.h:167-172` — FND-288941

## Suggested fix for FND-299533

Add a comment beside each normalizer recording the exact maximum and minimum, and a deterministic test or build-time assertion that feeds the all-mask witness through the carry loop and checks both limits.

## Suggested fix for FND-234311

Document that every input limb lies in 0 to 2^62 - 1, and assert that upper bound in p521_jacobi64_maybe_var.

## Suggested fix for FND-288941

Add a VERIFY_CHECK in p521_jacobi64_maybe_var after the posdivsteps call at line 647 bounding eta by 1 + 62 * P521_JACOBI64_ITERATIONS in both directions, or tighter by count + 1. Add a direct test with x = 2^520, whose eta reaches 521, asserting the returned sign and that budget changes alter convergence or fallback counts.
