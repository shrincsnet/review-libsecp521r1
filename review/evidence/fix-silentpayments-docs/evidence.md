# Recorded evidence — Correct Silent Payments rejection probability and document sender early-exit behavior

Question: Should the Silent Payments docs state the exact rejection set (0 or >= n) and say that the sender stops at the first invalid key?

## FND-160588 — Silent Payments docs give the rejection probability as (2^521 - n) / 2^521 but the code also rejects 0

- Severity: **informational** · Reviews: 3
- Full record: [FND-160588](https://shrincs.review/findings/FND-160588/)

libsecp521r1 silentpayments.md line 11 and secp521r1_silentpayments.h line 27 say masked hashes are rejected if 0 or at least n, with probability (2^521 - n)/2^521. The rejected set has 2^521 - n + 1 values. The stated bound below 2^-260 still holds (exact 2^-262.49); documentation only.

### What is happening

This is about the libsecp521r1 library, not SHRINCS itself. The formula counts only the values at or above n. The code rejects zero as well: the input hash and output tweak paths return failure when the scalar is zero or overflows, and the label path uses the secret-key loader, which rejects the same two cases. After masking there are 2^521 equally likely values, of which 2^521 - n + 1 are rejected, so the exact probability is (2^521 - n + 1) / 2^521. The stated inequality stays true: both expressions are about 2^-262.49.

### Why it matters

Only for readers who take the formula as exact, for example when deriving test expectations or comparing implementations. No code, test or constant depends on it, and the safety margin is unchanged.

## FND-132446 — Sender header omits first-invalid early return

- Severity: **informational** · Reviews: 2
- Full record: [FND-132446](https://shrincs.review/findings/FND-132446/)

The Silent Payments sender header describes only aggregate success or failure. Its seckey and keypair loops stop at the first invalid entry, skipping later work and making that position timing-observable. Neither public document states this; documentation only.

### What is happening

This finding is about libsecp521r1, not SHRINCS itself. In `modules/silentpayments/main_impl.h`, lines 211-231, both loops return at the first failed load, skipping later entries and output creation. The caller receives only 0, but the invalid entry's position determines the preceding key loads and additions. The public header does not explain this.

### Why it matters

A wrapper author could infer that only a single result for the whole call is observable, or expect every entry to be examined. Instead, the position and kind of the first invalid entry determine the failure work. A service that needs per-entry validity hidden cannot derive that behavior from the public documents. This is a documentation issue only: valid inputs complete both loops, and the intentional validity declassification is not challenged.
