# Changes and sources — Fix aliasing in p521_ge_from_bytes and cover off-curve decoder inputs

When buf aliases r, writing r->x clobbers the y bytes at buf+66, so valid points decode wrongly and an invalid y >= p can be accepted. The fix parses x and y into local field elements first, as p521_ge_to_bytes already does, and applies the same pattern in p521_sp_ge_from_bytes_checked. It also repeats the caller warning on p521_ge_from_bytes_ext and adds a canonical off-curve 132-byte test that p521_ge_is_valid_var must reject.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/group_impl.h` | p521_ge_from_bytes now parses x and y into locals and only writes *r afterwards, so an aliased input buffer is read intact. | [FND-163226](https://shrincs.review/findings/FND-163226/) |
| `p521/src/modules/silentpayments/main_impl.h` | The checked decoder uses the same temporaries pattern so it is safe if buf overlaps r. | [FND-163226](https://shrincs.review/findings/FND-163226/) |
| `p521/src/group.h` | Documented on the extended decoder declaration that it does not check the curve equation and that untrusted callers must call p521_ge_is_valid_var. | [FND-180292](https://shrincs.review/findings/FND-180292/) |