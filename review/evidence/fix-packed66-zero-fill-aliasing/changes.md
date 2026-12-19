# Changes and sources — Stop failed pubkey and label serialization from producing a valid P-521 point encoding

On P-521 the 66-byte all-zero buffer is the canonical encoding of a valid point. Failed serialization therefore leaves a buffer that parses as valid, and secp521r1_ec_pubkey_cmp can report invalid keys as equal. The PR changes the failure fill to an unparseable sentinel, makes cmp track key validity, and adds WARN_UNUSED_RESULT to the serializers.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/p521_impl.h` | Compare per-key serialization success before memcmp so a failed key never compares equal to the valid (0, y_even) point whose packed encoding is 66 zero bytes. | [FND-106209](https://shrincs.review/findings/FND-106209/) |