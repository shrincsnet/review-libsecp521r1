# Proposal & Decision Index — `rbitcoin-org/libsecp521r1`

| Bucket | Slug | Severity | Findings | Title / Question | Rationale |
| --- | --- | --- | --- | --- | --- |
| `draft_pr` | `branchless-adaptor-extract-flags` | low | FND-400428 | Harden range-flag combination in secp521r1_adaptor_extract against Clang -Oz branching | This is a targeted single-line hardening with a known remedy. |
| `draft_pr` | `branchless-normalize-equality` | low | FND-394166 | Make p521_fe_impl_normalize's modulus test branch-free on 9x58 | This is a specific, local code edit with a known remedy. |
| `draft_pr` | `fix-int128-struct-carry-branches` | low | FND-395296, FND-395320 | Compute int128_struct carries arithmetically to avoid secret-dependent branches | Both findings share the same file and root cause and have the same fix. One PR covers both. |
| `draft_pr` | `validate-pubkey-before-early-return` | low | FND-394003, FND-394953 | Load and validate pubkeys before early-returning on bad tweak or signature | Both findings describe the same short-circuit ordering in tweak_mul (FND-394953 is the same bug seen through a different lens). The same pattern appears in the schnorrsig functions. The fix is specific and unit-testable. |
| `draft_pr` | `xcore-scalar-borrow-barrier` | low | FND-394451 | Add value barriers to scalar subtract-borrow and cond_negate against xcore branch lowering | This is a specific, local edit following an existing in-file pattern. |
| `decision_issue` | `wipe-modinv64-var-locals` | low | FND-394171 | Decide scrubbing policy for variable-time modular inversion temporaries | There are several valid resolutions with different performance and policy trade-offs, so a maintainer decision is needed first. |
| `decision_issue` | `ctime-lowest-optimisation-lane` | informational | FND-394163 | Decide whether to run constant-time tests at the lowest optimisation level in CI | This is a CI policy and cost trade-off, not a self-contained code fix. |
