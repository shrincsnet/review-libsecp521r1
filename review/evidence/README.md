# Review evidence bundle

Source: `rbitcoin-org/libsecp521r1` · Pinned commit: `5576d1da6241` · Generated: `2027-01-02T12:32:52.720Z`

| Proposal | Changes | Evidence | Reproduction | Validation |
| --- | --- | --- | --- | --- |
| Harden range-flag combination in secp521r1_adaptor_extract against Clang -Oz branching | [changes](<./branchless-adaptor-extract-flags/changes.md>) | [evidence](<./branchless-adaptor-extract-flags/evidence.md>) | [reproduction](<./branchless-adaptor-extract-flags/reproduction.md>) | [validation](<./branchless-adaptor-extract-flags/validation.md>) |
| Make p521_fe_impl_normalize's modulus test branch-free on 9x58 | [changes](<./branchless-normalize-equality/changes.md>) | [evidence](<./branchless-normalize-equality/evidence.md>) | [reproduction](<./branchless-normalize-equality/reproduction.md>) | [validation](<./branchless-normalize-equality/validation.md>) |
| Load and validate pubkeys before early-returning on bad tweak or signature | [changes](<./validate-pubkey-before-early-return/changes.md>) | [evidence](<./validate-pubkey-before-early-return/evidence.md>) | [reproduction](<./validate-pubkey-before-early-return/reproduction.md>) | [validation](<./validate-pubkey-before-early-return/validation.md>) |
| Add value barriers to scalar subtract-borrow and cond_negate against xcore branch lowering | [changes](<./xcore-scalar-borrow-barrier/changes.md>) | [evidence](<./xcore-scalar-borrow-barrier/evidence.md>) | [reproduction](<./xcore-scalar-borrow-barrier/reproduction.md>) | [validation](<./xcore-scalar-borrow-barrier/validation.md>) |