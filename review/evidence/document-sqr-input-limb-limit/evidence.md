# Recorded evidence — Document and check the limb < 2^62 input limit of field squaring

Question: Should the 2^62 input limb limit of p521_fe_sqr_inner be stated in the header and enforced by the bounds check, rather than living only in the generator?

## FND-137256 — The sqr pre-shift limb limit is stated only in the generator, not in the header or bounds check

- Severity: **informational** · Reviews: 3
- Full record: [FND-137256](https://shrincs.review/findings/FND-137256/)

Confirmed: the binding input limit of p521_fe_sqr_inner (limbs < 2^62 for the a_i << 2 pre-shift) is stated only in the generator (gen_curve.py:51-52). The header advertises a looser 6.25% accumulator margin; neither the C bounds check nor the stress test catches a widening past 2^62.

### What is happening

This finding is about the field-arithmetic documentation of the external P-521 library, not the SHRINCS scheme. The square kernel pre-computes q_i = a_i << 2, exact only while limbs stay below 2^62 - the limit that actually binds it - stated only in the generator. The header states a looser margin for a different constraint; the shift sites carry no limit comment; the C bounds check states only the magnitude formula. If the C-side bound were widened past 2^62 with the generator constant unchanged, no safety net fires: the generator check certifies its own model, the C check compares limbs with the raised bound, and the stress test probes only the current bound.

### Why it matters

Today nothing is wrong: limbs reach at most 2^62 - 16, so the pre-shift has 64 counts of room. But a widening to about 16.5 limb units keeps every row inside 2^128, as the header suggests, while past 2^62 squaring silently returns wrong residues with all output limbs in range. Informational severity.
