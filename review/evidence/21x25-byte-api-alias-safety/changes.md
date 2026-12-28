# Changes and sources — Make 21x25 field byte parsers and serializer safe when input and output overlap

The 21x25 set_bytes_limit, set_bytes_mod and get_bytes stream output while still reading input. If the buffers overlap, unread limbs or bytes are overwritten, and for example the value 1 parses as 2^520+1. The 9x58 backend avoids this with a local copy, so the two backends currently differ in behavior.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_21x25_impl.h` | set_bytes_mod and set_bytes_limit now copy the 66 input bytes to a local buffer before writing limbs, so overlapping input and output no longer corrupt the parsed value. | [FND-124300](https://shrincs.review/findings/FND-124300/) |
| `p521/src/field_21x25_impl.h` | get_bytes now copies the limbs to a local array before writing output bytes, so an output buffer overlapping the input limbs cannot corrupt unread limbs. | [FND-121322](https://shrincs.review/findings/FND-121322/) |