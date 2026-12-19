# Changes and sources — Make secp521r1_keypair_sec safe when output aliases the keypair

The function zeroes seckey66 before copying from keypair->data. If the two buffers overlap, the secret is erased and the call still returns 1 with all-zero output. The PR moves the zeroing to the error path, uses memmove, and documents the aliasing behavior.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/extrakeys/main_impl.h` | Clear the output only when keypair is NULL and copy with memmove, so an aliased output keeps the secret instead of being zeroed while returning success. | [FND-113814](https://shrincs.review/findings/FND-113814/) |
| `p521/include/secp521r1_extrakeys.h` | Document that the output buffer may overlap the keypair's secret bytes. | [FND-113814](https://shrincs.review/findings/FND-113814/) |