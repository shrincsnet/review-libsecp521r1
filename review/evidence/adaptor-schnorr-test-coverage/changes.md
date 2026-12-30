# Changes and sources — Add missing adaptor, MuSig2 adaptor and aux_rand tests

Adaptor preverify and extract have no tests asserting rejection or NULL-point handling. The only MuSig2 adaptor test never produces an odd effective nonce. Every pinned Schnorr known-answer uses an aux_rand32 that is zero except the last byte. This PR adds those tests.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/test_verify.c` | Adds adaptor_preverify rejection tests (flipped z/R, wrong message/key/adaptor, malformed R, z >= n, R == T, static context). | [FND-174445](https://shrincs.review/findings/FND-174445/) |
| `p521/src/test_verify.c` | Adds adaptor_extract tests for NULL adaptor point, mismatched R, s/z >= n, s == z, wrong adaptor point, with sentinel-checked output zeroing. | [FND-172237](https://shrincs.review/findings/FND-172237/) |
| `p521/src/test_verify.c` | Adds a MuSig2 adaptor round trip with adaptor secret 3 that requires at least one odd effective nonce, checking partial/pre-signature verification, adaptation, verification and extraction. | [FND-323948](https://shrincs.review/findings/FND-323948/) |
| `p521/src/test_verify.c` | Checks that every aux_rand32 byte (0..31) changes Schnorr signatures and adaptor pre-signatures, and that NULL aux equals 32 zero bytes. | [FND-165093](https://shrincs.review/findings/FND-165093/) |