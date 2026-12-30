# Changes and sources — Cover HD zero-child rejection and the Schnorr verify fallback in exhaustive-order tests

The small-order build enables the HD module but never calls it, so the zero-child rejection (which fires about 1 in 7 there) is never run. The Schnorr verify-equation fallback and its rejection returns are also unexecuted in any build. Add direct tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests_exhaustive_order_impl.h` | Add an HD derivation loop to the small-order driver so the zero-child rejection in secp521r1_hd_derive_priv is actually reached and its outputs are checked. | [FND-142923](https://shrincs.review/findings/FND-142923/) |