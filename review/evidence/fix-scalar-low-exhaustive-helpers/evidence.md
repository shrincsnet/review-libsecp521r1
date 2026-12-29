# Recorded evidence — Fix small-order scalar helpers (cadd_bit, inverse aliasing) and cover their codec edge cases

Question: Should the small-order scalar_low helpers handle all valid bit positions and aliased inverse calls, and should the exhaustive tests exercise overflow encodings?

## FND-270771 — p521_scalar_cadd_bit in scalar_low_impl.h silently drops bit >= 32 and shifts 1U past 16 bits

- Severity: **low** · Reviews: 3
- Full record: [FND-270771](https://shrincs.review/findings/FND-270771/)

Under EXHAUSTIVE_TEST_ORDER, p521_scalar_cadd_bit (scalar_low_impl.h:65-72) omits any upper VERIFY_CHECK on bit, skips bit >= 32 (failing all 489 valid bits 32..520 across orders 7, 17, 61), and shifts 1U << bit instead of (uint32_t)1 << bit, causing UB on 16-bit int hosts.

### What is happening

This finding is about `libsecp521r1`, not SHRINCS itself. In `p521/src/scalar_low_impl.h` (lines 65-72), `p521_scalar_cadd_bit` omits any upper-bound `VERIFY_CHECK` on `bit` and silently drops every `bit >= 32` instead of adding `2^bit mod EXHAUSTIVE_TEST_ORDER`, even though `2^bit` is never zero modulo any supported odd prime order (`7`, `17`, or `61`). Line 69 also shifts `1U << bit` as `unsigned int` rather than `uint32_t`, causing shift-width undefined behavior for bits `16..31` on 16-bit `unsigned int` hosts permitted by `src/assumptions.h` (line 27).

### Why it matters

Low impact. Production builds compile `scalar_impl.h` and current exhaustive-order tests do not call `p521_scalar_cadd_bit`, so no runtime security property is broken today. However, any exhaustive-order caller invoking `p521_scalar_cadd_bit` at valid bits `32..520` silently gets the wrong scalar with zero diagnostic even in `VERIFY` builds, and bits `16..31` invoke undefined behavior on 16-bit `int` targets.

## FND-141606 — No call aliases the small-order inverse, and its own guard is satisfied by the write that breaks it

- Severity: **informational** · Reviews: 3
- Full record: [FND-141606](https://shrincs.review/findings/FND-141606/)

All nine test calls and all three production calls pass distinct objects, so nothing reaches the aliasing path. The routine zeroes its output before reading its input, so an aliased call returns zero, and the assertion meant to catch that passes because the input is now zero too.

### What is happening

Nothing calls it that way. Every call in the tree passes two distinct objects, in the tests and in
production alike, and the nearest approach is two different elements of one array.

Two things are worth adding. The fault is self-masking: the routine assigns zero to its output
before the search reads its input, so an in-place call destroys the input, the search can never
succeed, and the closing assertion, which permits a zero result for a zero input, is satisfied by the
very write that caused the fault. A checked build reports nothing.

And the full-size code does not behave this way. It copies the input into a local, works there, and
writes the output last, so in-place use is safe. The two implementations of one interface disagree,
and the small-order one is the exception.

### Why it matters

Not for anything shipped: that file is compiled only for the exhaustive test build. It matters as a
contract, because the real code sets an expectation the test build does not keep.

## FND-125160 — Exhaustive scalar codec tests omit overflow boundaries and wide/seckey wrappers, contradicting null result

- Severity: **informational** · Reviews: 2
- Full record: [FND-125160](https://shrincs.review/findings/FND-125160/)

Confirms MIS-002666 on GRV-083322: ex_test_scalar in tests_exhaustive_order_impl.h:74-116 calls only get_b66 and set_b66 on canonical a in [0..ORDER-1] (never taking overflow branch L80), omits direct wide/seckey calls and all four named overflow inputs, and is an actionable coverage gap.

### What is happening

Closing a confirmed unit-test coverage gap on a separate implementation as a null result misclassifies an actionable informational finding. Under small-order exhaustive builds, the library compiles a dedicated small-order scalar codec file rather than the full-order scalar implementation, so full-order unit tests do not execute or guard it. The exhaustive scalar loop tests only canonical residues below the group order through the base byte parser and serializer, never triggers the overflow reduction branch, never directly calls the wide or secret-key wrappers, and never supplies any of the four out-of-range boundaries.

### Why it matters

Yes for audit accuracy and regression coverage. While the current small-order codec arithmetic is correct, a future regression in out-of-range reduction or secret-key rejection for exhaustive builds would pass the exhaustive scalar unit test undetected.
