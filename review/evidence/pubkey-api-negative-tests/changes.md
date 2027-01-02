# Changes and sources — Add pubkey load, combine and parse boundary tests

Today the only key that pubkey_load rejects is the all-zero key, so removing the curve check or a range check breaks no test. Combine is never tested with n = 0, a NULL entry, or identical keys, and the parsers are never tested with partly overlapping buffers. The PR adds these cases.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds tests for off-curve/out-of-range keys, combine with n = 0 and a NULL entry, combining identical keys against a doubling, and parsing from partly overlapping input. | [FND-388852](https://shrincs.review/findings/FND-388852/) · [FND-388147](https://shrincs.review/findings/FND-388147/) · [FND-391625](https://shrincs.review/findings/FND-391625/) · [FND-389688](https://shrincs.review/findings/FND-389688/) |
| `p521/src/p521_impl.h` | Makes secp521r1_ec_pubkey_parse finish reading its input before clearing the output, so partly overlapping buffers parse the same as separate ones. | [FND-389688](https://shrincs.review/findings/FND-389688/) |