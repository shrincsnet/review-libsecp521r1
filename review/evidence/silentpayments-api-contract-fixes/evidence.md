# Recorded evidence — Make Silent Payments error and empty-input behavior match the header

Question: Should secp521r1_silentpayments_sender_create_outputs zero generated_outputs before every early illegal-argument return, and should the recipient scan header document that an empty output list returns 0 with zero matches?

## FND-108602 — sender_create_outputs skips the promised zeroing of generated_outputs on three early illegal-argument returns

- Severity: **informational** · Reviews: 2
- Full record: [FND-108602](https://shrincs.review/findings/FND-108602/)

In rbitcoin-org/libsecp521r1, the Silent Payments sender header says generated_outputs are zeroed on error, illegal arguments included. Three early checks (unbuilt context, NULL recipients, NULL output pointer) return 0 before the zeroing loop. Confirmed by execution.

### What is happening

This is about the libsecp521r1 library, not SHRINCS itself. Three early argument checks in the sender function return 0 before it clears the outputs (modules/silentpayments/main_impl.h, lines 177, 179 and 182). These are an unbuilt context, a missing recipients array, and a missing output pointer partway through the array. When the caller's illegal-argument handler returns instead of aborting, the function reports failure but leaves some or all outputs exactly as the caller left them. Every later failure does clear them.

### Why it matters

There is no security impact: the outputs are public keys, the default handler aborts, and the affected paths need an illegal argument. A caller who follows the documented guarantee, and treats cleared outputs as a failure signal or reuses output buffers between calls, could read stale keys from an earlier call as new outputs.

## FND-112413 — Recipient scan docs omit the failure result for an empty list

- Severity: **informational** · Reviews: 2
- Full record: [FND-112413](https://shrincs.review/findings/FND-112413/)

The P-521 header expressly allows null arrays for a zero count. It leaves out the status. Even with all other inputs valid, an empty list yields failure and zero matches. A completed scan with no matches has the same count and a different status.

### What is happening

A caller who passes an empty list and meets the other requirements gets a failure status and a match count of zero. The header does not say that a successful scan requires at least one output.

### Why it matters

Consider a caller that filters a list before scanning. If the filter removes every entry, the caller might expect a successful scan with no matches. It could instead interpret the failure as a problem with a key or the transaction summary. The count alone cannot distinguish those cases.
