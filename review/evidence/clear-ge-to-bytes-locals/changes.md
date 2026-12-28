# Changes and sources — Clear secret-derived coordinate copies in p521_ge_to_bytes

p521_ge_to_bytes copies the point coordinates into stack-local field elements, normalizes and serializes them, then returns without clearing them. The change adds p521_fe_clear calls for both locals at the end of the function so secret-derived values do not linger on the stack.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/group_impl.h` | Wipe the local x and y field-element copies at the end of p521_ge_to_bytes so secret-derived coordinates are not left on the stack. | [FND-172478](https://shrincs.review/findings/FND-172478/) |