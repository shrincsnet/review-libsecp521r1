# Changes and sources — Keep build outputs separate per window-size configuration

When .flags and a table object have equal timestamps, GNU Make can keep an object built with the previous window size, and the next build sees the new flags as already saved. Per-configuration output directories remove the stale-object risk.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/Makefile` | Place all build outputs in a directory keyed by window size and a checksum of the build flags, add a check that different windows get different directories, and make clean remove every configuration. | [FND-163182](https://shrincs.review/findings/FND-163182/) |
| `p521/README.md` | Document the per-configuration build directory layout so users know changing options now builds in a fresh directory. | [FND-163182](https://shrincs.review/findings/FND-163182/) |