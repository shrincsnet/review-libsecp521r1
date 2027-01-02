# Verification & Combined Compatibility — `rbitcoin-org/libsecp521r1`

Pinned commit: `5576d1da62415864b2046e0e208ad63f89d95258`

## Per-Proposal Sandbox Checks

| Branch | Files changed | Lines (+/-) | Command | Result |
| --- | --- | --- | --- | --- |
| `proposal/branchless-adaptor-extract-flags` | 1 | +7/-1 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/branchless-normalize-equality` | 1 | +9/-1 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/validate-pubkey-before-early-return` | 2 | +17/-16 | `make -C p521 check -j$(nproc)` | PASS |
| `proposal/xcore-scalar-borrow-barrier` | 1 | +18/-7 | `make -C p521 check -j$(nproc)` | PASS |

## 3-Way Combined Merge Check

- Status: **CLEAN**
- Detail: All 4 proposal branches combined cleanly onto pinned main (4 total files touched).
- Combined changed files (4): `p521/src/field_9x58_impl.h`, `p521/src/modules/schnorrsig/main_impl.h`, `p521/src/p521_impl.h`, `p521/src/scalar_impl.h`
