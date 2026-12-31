# Reproduction — Prevent derived child key from spilling to uncleared stack in HD private derivation

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/README.md`
- `p521/src/modules/hd/main_impl.h`

## Cited source locations

- `p521/src/modules/hd/main_impl.h:139-209` (`secp521r1_hd_derive_priv`) — FND-343870
- `p521/include/secp521r1_hd.h:80-98` (`secp521r1_hd_derive_priv`) — FND-343870
- `p521/README.md:74-75` — FND-343870

## Suggested fix for FND-343870

Mark p521_scalar_get_b66 and p521_scalar_is_zero noinline on secret scalar paths, insert a compiler optimization barrier (such as an empty volatile asm memory clobber on child_d) between lines 185 and 193 so caller-frame CSE cannot hoist child_d loads across memcpy, or use compiler zero-call-used-regs / stack-scrubbing support.
