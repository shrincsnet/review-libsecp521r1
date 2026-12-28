# Recorded evidence — Add a CI job that builds with VERIFY and memory checking together

Question: Should CI run the tests with VERIFY enabled together with MSan or Valgrind so the cmov destination definedness checks actually execute?

## FND-180608 — No CI job combines VERIFY with memory checking, so cmov destination checks never run

- Severity: **low** · Reviews: 3
- Full record: [FND-180608](https://shrincs.review/findings/FND-180608/)

The cmov destination definedness checks act only with VERIFY plus MSan or VALGRIND, but every CI job supplies at most one of the two, on both field backends, so the checks are a no-op in all CI runs.

### What is happening

No continuous-integration job supplies both halves. The MSan jobs omit VERIFY, the valgrind jobs omit VERIFY, the one VERIFY matrix row has no memory checking, and the driver script explicitly skips its extra VERIFY pass under MSan or valgrind. Both field backends are affected, so the destination checks never run.

### Why it matters

Only as defence in depth. Current callers initialize their destinations, so nothing is broken today. But the check exists because bit-precise tracking hides an undefined destination when the selected word overwrites it; without any job activating it, an edit dropping an initializer would pass every job.
