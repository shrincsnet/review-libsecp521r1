# Changes and sources — Prevent derived child key from spilling to uncleared stack in HD private derivation

At -O3 on ARM Cortex-M0/M3 (clang 18 and 22, arm-none-eabi-gcc 13), common-subexpression elimination in secp521r1_hd_derive_priv spills 288-425 bits of the derived child_d to stack slots that are never wiped. The fix is a small, local change to the derivation function: stop the compiler hoisting child_d loads across the cleanup, and keep the secret-scalar helpers from being inlined in a way that creates the spill. The README's secret-handling note should also state the guarantee as best-effort.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/hd/main_impl.h` | Add a compiler barrier macro and apply it to child_d after it is computed and before cleanup so optimized builds cannot leave copies in unwiped stack slots. | [FND-343870](https://shrincs.review/findings/FND-343870/) |
| `p521/README.md` | Document that stack scrubbing is best-effort and mention the barrier used in HD private derivation. | [FND-343870](https://shrincs.review/findings/FND-343870/) |