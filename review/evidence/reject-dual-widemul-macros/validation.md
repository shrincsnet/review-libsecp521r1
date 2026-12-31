# Validation — Reject builds that define both INT128 and INT64 wide-multiply macros

- Command: `make -C p521 check -j$(nproc)`
- Result: `make -C p521 check -j$(nproc)` passed (exit 0).
