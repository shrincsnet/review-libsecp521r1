# Verification & Combined Compatibility — `rbitcoin-org/libsecp521r1`

Pinned commit: `5576d1da62415864b2046e0e208ad63f89d95258`

## Per-Proposal Sandbox Checks

| Branch | Files changed | Lines (+/-) | Command | Result |
| --- | --- | --- | --- | --- |
| `proposal/clear-secret-scratch-in-field-group` | 3 | +49/-2 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/field-invariant-checks-and-bound-docs` | 4 | +15/-3 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/fix-int-width-assumptions` | 5 | +15/-12 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/fix-comb-table-bounds` | 3 | +8/-2 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/fuzz-adaptor-distinct-points` | 1 | +10/-6 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/keypair-sec-alias-safety` | 2 | +9/-2 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/silentpayments-api-contract-fixes` | 2 | +15/-1 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/harden-precompute-generators` | 4 | +19/-6 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/stage-adaptor-presig-before-output` | 1 | +11/-4 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/atomic-gen-curve-header-writes` | 2 | +100/-4 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/fix-scalar-get-bits-return-type` | 2 | +5/-5 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/add-hd-boundary-and-even-y-adaptor-vectors` | 1 | +49/-0 | `make -C p521 check -j$(nproc)` | PASS |

## 3-Way Combined Merge Check

- Status: **CONFLICTS DETECTED**
- Detail: 2 of 12 proposal branches had overlapping hunks: proposal/harden-precompute-generators, proposal/add-hd-boundary-and-even-y-adaptor-vectors.
- Combined changed files (24): `p521/fuzz/fuzz_p521.c`, `p521/include/secp521r1_extrakeys.h`, `p521/include/secp521r1_hd.h`, `p521/include/secp521r1_silentpayments.h`, `p521/src/curves/secp521r1_field_mul.h`, `p521/src/ecmult_compute_table_impl.h`, `p521/src/field_21x25_impl.h`, `p521/src/field_9x58_impl.h`, `p521/src/modinv32_impl.h`, `p521/src/modinv64.h`, `p521/src/modinv64_impl.h`, `p521/src/modules/extrakeys/main_impl.h`, `p521/src/modules/hd/main_impl.h`, `p521/src/modules/schnorrsig/main_impl.h`, `p521/src/modules/silentpayments/main_impl.h`, `p521/src/precompute_ecmult.c`, `p521/src/precompute_ecmult_gen.c`, `p521/src/precomputed_ecmult_gen.h`, `p521/src/scalar.h`, `p521/src/scalar_impl.h`, `p521/src/test_verify.c`, `p521/src/tests_exhaustive_order_impl.h`, `p521/tools/gen_curve.py`, `p521/tools/test_gen_curve_atomic.py`
