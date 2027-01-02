# Recorded evidence — Include the portability assumptions header from modinv32_impl.h

Question: Should modinv32_impl.h include src/assumptions.h itself so that no unit can reach its shift code without the shift asserts?

## FND-389104 — p521 perf/fe_bench_one.c compiles modinv32_impl.h in the INT64 lane without src/assumptions.h

- Severity: **informational** · Reviews: 2
- Full record: [FND-389104](https://shrincs.review/findings/FND-389104/)

Census of all 17 p521 units at 5576d1da: six of the seven int64 units that reach p521/src/modinv32_impl.h also compile src/assumptions.h, but perf/fe_bench_one.c (-DBENCH_TAG=p521, built by make all and make bench) reaches it via field_21x25_impl.h L13 and never includes the shift asserts.

### What is happening

Whether the assertions are compiled depends on the unit. I preprocessed every unit the build compiles in six configurations, recording the files each reaches. Six of the seven int64 units that reach the inversion file also reach the assertion header; the field benchmark unit reaches it through the 21x25 field header and never includes it. A planted false assertion stopped those six and left the benchmark compiling.

### Why it matters

Only that benchmark object loses the check; the library, test, tool and constant-time units keep it. Emitted code is unchanged on any compiler that shifts arithmetically, i.e. every supported one. On one that does not, the library would stop at compile time while the benchmark would build and time the same code, publishing numbers the library rejects. A build-consistency gap, not a consensus deviation.
