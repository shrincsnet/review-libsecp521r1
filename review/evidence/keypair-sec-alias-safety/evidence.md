# Recorded evidence — Make secp521r1_keypair_sec safe when output aliases the keypair

Question: Should secp521r1_keypair_sec avoid zeroing the output before copying from the keypair, so an aliased buffer is not erased while the call returns success?

## FND-113814 — Aliased keypair_sec erases secret before copy and returns 1

- Severity: **informational** · Reviews: 2
- Full record: [FND-113814](https://shrincs.review/findings/FND-113814/)

GRV-074287 (L4-5, L24) confirms secp521r1_keypair_sec (extrakeys/main_impl.h:64-71) zeroes seckey66 at L67 before L69 memcpy from keypair->data[0..65], returning 1 with all-zero output and UB on overlap while stating no non-overlap rule, yet classifies it as a null-result ('not a defect').

### What is happening

When `seckey66` aliases or overlaps `keypair->data[0..65]`, line 67 (`memset(seckey66, 0, 66)`) destroys the stored secret before line 69 (`memcpy(seckey66, &keypair->data[0], 66)`) reads it, line 69 invokes ISO C overlapping-`memcpy` undefined behavior, and line 70 still returns `1` (success) with an all-zero buffer. Because the header neither qualifies the parameters as `restrict` nor documents a non-overlap requirement, silently erasing a caller's secret key while reporting success is a real API/implementation defect rather than a null result.

### Why it matters

Existing in-repo callers pass separate buffers, so normal calls are unaffected; however, any external caller attempting in-place extraction loses its secret key silently with `return 1` and hits `memcpy` UB without violating any documented precondition.
