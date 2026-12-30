# Recorded evidence — Enforce expected byte lengths for generated test vectors

Question: Should gen_moduledata.py or test_verify.c reject a master SHAKE vector that is not exactly 130 bytes before it is compared with fixed-offset memcmp?

## FND-122913 — Master vector record audits hd.txt instead of shake256.txt and misses fixed-offset test_verify over-read

- Severity: **informational** · Reviews: 3
- Full record: [FND-122913](https://shrincs.review/findings/FND-122913/)

Confirms MIS-002626 on GRV-082321: GRV-082321 audited unused hd.txt hd/master.input (131B) instead of shake256.txt master (130B). gen_moduledata.py accepts even-truncated hex and emits a shorter p521_rv_shake_master[], causing OOB memcmp reads at test_verify.c:183-184.

### What is happening

This finding is about an earlier null-result record on `rbitcoin-org/libsecp521r1`, not about the SHRINCS scheme itself. That record audited `hd.txt` line 1 (`hd/master.input`, 131 bytes, unused in tests) instead of `shake256.txt` line 1 (`master`, 130 bytes), wrongly claimed the 260-hex-character length does not match, and missed that even-length truncation of `master` emits a shorter `p521_rv_shake_master` array that `test_verify.c` lines 183-184 read out of bounds.

### Why it matters

The defect affects test-vector generation rather than production library code, so committed vectors are unaffected. However, an edited or truncated `shake256.txt` vector silently compiles into an out-of-bounds `memcmp` read in `test_verify.c`, and the earlier record wrongly dismisses the truncation risk by inspecting the wrong file.
