# Changes and sources — Build adaptor pre-signature in a local buffer and copy out only after verification

Today the candidate pre-signature is written straight into the caller's buffer and checked afterward. A faulty or unverified value is therefore briefly visible to anyone watching the output page. The fix stages the 132 bytes locally, runs preverify on the local copy, copies out on success, and clears the local buffer on every exit.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/schnorrsig/main_impl.h` | Build and self-verify the pre-signature in a local buffer, copy to presig132 only on success, zero it on failure, and clear the local buffer on exit. | [FND-113547](https://shrincs.review/findings/FND-113547/) |