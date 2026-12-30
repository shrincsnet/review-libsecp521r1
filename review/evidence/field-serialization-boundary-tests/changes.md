# Changes and sources — Add field byte-parsing boundary tests and stop stale buffers hiding zero-output failures

Adds deterministic cases for 2^512-1 and 2^512 round-trips, and for each of bits 521-527 rejected by set_bytes_limit. Also pre-fills the output buffer with non-zero bytes before the zero-vector mul/sqr/inv checks, so a zero result must actually overwrite stale data.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Added 2^512 - 1 / 2^512 round-trip and increment checks, plus a loop rejecting each single high bit (0x02..0x80) on zero and p-1 tails. | [FND-121568](https://shrincs.review/findings/FND-121568/) · [FND-256746](https://shrincs.review/findings/FND-256746/) |
| `p521/src/tests.c` | Fill output buffers with 0xaa and set the result element non-zero before mul, sqr and inv so zero results must be actively written. | [FND-121139](https://shrincs.review/findings/FND-121139/) |