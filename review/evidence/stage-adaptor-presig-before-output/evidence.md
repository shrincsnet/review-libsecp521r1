# Recorded evidence — Build adaptor pre-signature in a local buffer and copy out only after verification

Question: Should secp521r1_adaptor_presign write (R, z) to the caller's presig132 only after the self-verify succeeds?

## FND-113547 — secp521r1_adaptor_presign writes unverified (R, z) to caller presig132 before self-verify completes

- Severity: **low** · Reviews: 2
- Full record: [FND-113547](https://shrincs.review/findings/FND-113547/)

A prior null-result note on libsecp521r1 dismisses transient exposure of a faulty pre-signature in presig132 by assuming any observer already sees keypair->data and stack sk. Because lines 181-182 write directly to caller presig132 before L188 preverify, an output-page observer sees it.

### What is happening

This finding is about libsecp521r1 and that null-result note, not the SHRINCS scheme itself. In `p521/src/modules/schnorrsig/main_impl.h`, lines 181-193, `secp521r1_adaptor_presign` writes the unverified candidate `(R, z)` directly into the caller-provided output buffer `presig132` (lines 181-182) before running `secp521r1_adaptor_preverify` (line 188) and zeroing `presig132` on failure (line 192). If `presig132` sits in a shared output page, IPC buffer, or DMA region while `keypair` and stack `sk` remain in private memory, an observer mapped only to the output page can read the rejected faulty `(R, z)` during pre-verification without accessing `keypair->data` or `sk`.

### Why it matters

Impact is informational. Under a normal single-process C11 caller, `secp521r1_declassify` is a production no-op and `presig132` is zeroed before `0` is returned. However, the note's blanket dismissal fails for isolated output-buffer threat models where a faulty pre-signature can aid differential fault key recovery.
