# Recorded evidence — Zero outputs on every failure path in hd_key_id and the HD serializers

Question: Should secp521r1_hd_key_id and secp521r1_hd_xpub_serialize always zero their output buffers on failure, including when pubkey_load rejects the key or a NULL argument is passed?

## FND-118600 — secp521r1_hd_key_id leaves out32 unzeroed on pubkey_load rejection

- Severity: **informational** · Reviews: 3
- Full record: [FND-118600](https://shrincs.review/findings/FND-118600/)

Public API secp521r1_hd_key_id (p521/src/modules/hd/main_impl.h:35-45) returns 0 without zeroing out32 when secp521r1_pubkey_load rejects noncanonical 66-byte field elements or off-curve points, refuting the claim that every public API zeroes output buffers on rejection.

### What is happening

The public function secp521r1_hd_key_id in the HD module is an exception to that universal claim. It validates that the output pointer is non-null, then calls secp521r1_pubkey_load to decode the input public key. When a 66-byte coordinate is at least the field prime or the point is off-curve, pubkey_load fails and secp521r1_hd_key_id immediately returns zero without clearing the 32-byte output buffer. Because the buffer is only written on success, any pre-existing bytes remain untouched.

### Why it matters

This is an output-hygiene gap rather than a secret-leakage specification discrepancy. Callers that properly check the zero return value are unaffected, but callers assuming failed API calls always clear output buffers could read stale data.

## FND-137626 — HD extended-public-key serializer leaves output stale on NULL input under returning callback

- Severity: **low** · Reviews: 2
- Full record: [FND-137626](https://shrincs.review/findings/FND-137626/)

secp521r1_hd_xpub_serialize checks out146 then xpub with ARG_CHECK before any memset; with a returning illegal_callback and xpub NULL it returns 0 leaving all 146 caller bytes untouched. Sibling hd_xpub_pubkey zeroes its output before the xpub check; no test covers NULL HD pointers.

### What is happening

When the extended-key pointer is null and the callback returns, the 146-byte output remains whatever the caller held. The sibling function that extracts a public key zeroes its output before testing the extended-key pointer, so the same illegal call leaves zeroed output there. The secret-key serializer uses the same order as the public-key serializer and likewise leaves its output untouched on a null input.

### Why it matters

This is an API failure-path inconsistency and an untested edge case. The default callback aborts and the declarations are marked warn-unused-result, so normal callers are unaffected; a caller using a returning callback and reusing an output buffer gets neither a fresh error sentinel nor the sibling function's zeroed bytes.
