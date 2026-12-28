# Changes and sources — Add a CI job that builds with VERIFY and memory checking together

The cmov destination checks only act when VERIFY is combined with MSan or VALGRIND, but every CI job supplies at most one of them. Add a job or matrix row per field backend that enables both, so the checks stop being a no-op.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/ci/ci.sh` | Build and run ctime_tests a second time with -DVERIFY under MSan or valgrind so the cmov destination checks are exercised on each field backend row. | [FND-180608](https://shrincs.review/findings/FND-180608/) |