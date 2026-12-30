# Changes and sources — Add negative and encoding tests for public key parsing

The tests only assert rejection of a few packed66 prefix bits. They never pass x = p, wrong-length buffers, cross-length prefix aliases or non-zero spare bits in the 67/133-byte forms. They also never check that the 133-byte serializer emits 0x04. Mutations of the parser or serializer in these areas currently pass every suite.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds test_pubkey_parse_negative covering x = p, all 252 invalid packed66 prefix bytes, cross-length prefix aliases, lengths 65/68/132/134, spare-bit flips in 67/133-byte keys, and the 0x04 serializer prefix, and runs it from the ECDH test. | [FND-132734](https://shrincs.review/findings/FND-132734/) · [FND-176954](https://shrincs.review/findings/FND-176954/) · [FND-237715](https://shrincs.review/findings/FND-237715/) · [FND-125609](https://shrincs.review/findings/FND-125609/) · [FND-119912](https://shrincs.review/findings/FND-119912/) |
| `p521/tools/reference.py` | Mirrors the x = p rejection in the Python reference self-check for both packed and SEC 1 decoders. | [FND-132734](https://shrincs.review/findings/FND-132734/) |