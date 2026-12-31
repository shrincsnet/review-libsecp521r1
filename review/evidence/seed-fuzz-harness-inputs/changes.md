# Changes and sources — Make fuzz runs reach Schnorr verify, adaptor preverify, recovery and HD parsers

In the CI fuzz runs, no input passes the pubkey parse that gates the Schnorr and adaptor harness, the compact-signature parse for recover-then-verify, or the 7-byte HD header compare. These checks are never executed. Seeding parser-valid inputs, or reducing bytes into range, makes them run.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/fuzz/fuzz_p521.c` | The standalone runner now injects a valid packed public key for Schnorr/adaptor inputs, in-range r and s for recovery inputs, and full private/public HD headers so these harnesses get past their parsers. | [FND-121906](https://shrincs.review/findings/FND-121906/) · [FND-124542](https://shrincs.review/findings/FND-124542/) · [FND-170438](https://shrincs.review/findings/FND-170438/) |
| `p521/README.md` | Notes that the fuzz runner's inputs are shaped to reach the deeper harness code. | [FND-121906](https://shrincs.review/findings/FND-121906/) · [FND-124542](https://shrincs.review/findings/FND-124542/) · [FND-170438](https://shrincs.review/findings/FND-170438/) |