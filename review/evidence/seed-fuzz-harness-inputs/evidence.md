# Recorded evidence — Make fuzz runs reach Schnorr verify, adaptor preverify, recovery and HD parsers

Question: Should the standalone fuzz runner and libFuzzer target get seed inputs that pass each harness's input parser?

## FND-121906 — check-fuzz and 5000-run libFuzzer never call secp521r1_schnorrsig_verify or secp521r1_adaptor_preverify

- Severity: **informational** · Reviews: 3
- Full record: [FND-121906](https://shrincs.review/findings/FND-121906/)

In libsecp521r1's two CI fuzz runs (4000 fixed inputs; libFuzzer with 5000 runs and no corpus) no input passes the public-key parse that gates the Schnorr harness: secp521r1_schnorrsig_verify and secp521r1_adaptor_preverify are called 0 times, measured with coverage.

### What is happening

This is about the fuzz harness of the P-521 library libsecp521r1, not about SHRINCS. Counted with coverage, no input passes that parse in either way the library's CI runs the harness. The standalone runner's 4000 fixed inputs call the two functions 0 times. libFuzzer at the Makefile's 5000 runs, tried with five seeds, also calls them 0 times and does not get one public key parsed in any harness.

### Why it matters

As a gap in testing. The sanitizer fuzzing the README names does not execute the signature verification code, so a memory-safety defect there on malformed input would pass CI. Other tests do run these functions on valid signatures, and 2,000,000 libFuzzer runs reach them 307,535 times without a report.

## FND-124542 — check-fuzz never evaluates the recover-then-verify check: no input passes the selector-3 scalar parse

- Severity: **informational** · Reviews: 3
- Full record: [FND-124542](https://shrincs.review/findings/FND-124542/)

Of the 4000 fixed inputs of libsecp521r1's standalone fuzz runner (make check-fuzz), 500 select the recovery harness and 120 are long enough, but none passes parse_compact: each has r or s at or above the group order, so the check that a recovered signature verifies is evaluated 0 times.

### What is happening

This is about the fuzz harness of libsecp521r1, not about SHRINCS. That check is never evaluated.
The harness reaches its parser 120 times and stops there every time, because
`parse_compact` needs both 66-byte scalars below the group order and no input has them. So
`secp521r1_ecdsa_recover` is never called with a parsed signature, and the recover, convert,
normalise and verify sequence behind it never runs under the sanitizers.

### Why it matters

As a gap in testing, not a defect in the code under it. The README covers all eight harnesses, so
a reader takes recovery to be fuzzed; a memory-safety fault there on malformed input would pass
this job. Recovery is not untested altogether — `test_verify.c` line 715 recovers one valid RFC
6979 vector — but one fixed vector is not what the README promises.

## FND-170438 — check-fuzz calls the HD extended-key parsers 226 times and no call passes the 7-byte header compare

- Severity: **informational** · Reviews: 3
- Full record: [FND-170438](https://shrincs.review/findings/FND-170438/)

Compiled coverage of the standalone runner: 226 of its 4000 inputs reach the HD harness, every one is refused at the first byte of the header compare, so both round-trip checks behind it run 0 times. A seeded magic+version prefix still passes 0; the full 7-byte header passes 226.

### What is happening

Neither assertion is ever evaluated by the job that ships. The harness reaches both parse entry
points 226 times in a run, and every call is refused at the validator's first test, a compare of
the 7 leading header bytes. On the compiled target, the longest matching prefix over those inputs
is zero bytes. Everything behind that compare — the depth-0 metadata test, the scalar range test
and the packed66 point decoder — therefore runs zero times here.

### Why it matters

As a gap in testing, not a deviation in the code beneath it. A memory-safety fault in those
decoders on malformed input would pass this job: under the sanitizers they never see an input here.
Fixed vectors in `p521/src/test_verify.c` do run them, but fixed vectors are not what the README
describes.
