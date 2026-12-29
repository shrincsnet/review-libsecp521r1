# Recorded evidence — Keep build outputs separate per window-size configuration

Question: Should the P-521 build keep objects and generated tables in a separate directory per configuration so changing window options cannot reuse stale precomputed_ecmult.o?

## FND-163182 — P-521 make can keep the previous window size when .flags and a table object have equal timestamps

- Severity: **low** · Reviews: 3
- Full record: [FND-163182](https://shrincs.review/findings/FND-163182/)

A rapid window change in one P-521 build directory can leave precomputed_ecmult.o at window 4 while the other objects use 13 or 5. GNU Make can see equal modification times even after rewriting .flags. The next identical build sees the requested flags already saved.

### What is happening

In libsecp521r1, make can record the new window size while keeping a table object built with the previous size. A change forces make to rewrite the file that records the options. If make sees the same modification time for that file and the old object, it can skip recompiling the object.

### Why it matters

A developer who first builds the table at window 4 and immediately requests the library at window 13 can get a new archive containing the old four-entry table alongside code compiled for 2,048 entries. Repeating the second command can keep that archive because the saved options already say 13.
