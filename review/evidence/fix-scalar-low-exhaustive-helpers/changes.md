# Changes and sources — Fix small-order scalar helpers (cadd_bit, inverse aliasing) and cover their codec edge cases

In exhaustive-order builds, cadd_bit silently ignores bits >= 32 and uses a 1U shift. The small-order inverse zeroes its output before reading an aliased input. The exhaustive scalar tests also never feed overflow inputs to the parsers. This PR fixes the helpers and adds the missing tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/scalar_low_impl.h` | cadd_bit now asserts bit < 521 and adds 2^bit mod the order using uint32_t doubling, so no valid bit is dropped and no int-width shift remains. | [FND-270771](https://shrincs.review/findings/FND-270771/) |
| `p521/src/scalar_low_impl.h` | The small-order inverse copies its input into a local and writes the output last, matching the full-size version and making in-place calls safe. | [FND-141606](https://shrincs.review/findings/FND-141606/) |
| `p521/src/tests_exhaustive_order_impl.h` | Added an in-place inverse check and a codec test covering the group order, order-1, 2^521-1, 2^521 and all-0xff through the byte, wide and seckey parsers. | [FND-141606](https://shrincs.review/findings/FND-141606/) · [FND-125160](https://shrincs.review/findings/FND-125160/) |