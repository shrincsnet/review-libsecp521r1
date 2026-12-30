# Recorded evidence — Document adaptor adapt output and extract NULL-adaptor-point requirements

Question: Should the adaptor adapt and extract header comments state their zero-s output behavior and the verification required when the adaptor point is NULL?

## FND-121092 — Adaptor adapt header omits how a zero s differs from an all-zero output

- Severity: **informational** · Reviews: 2
- Full record: [FND-121092](https://shrincs.review/findings/FND-121092/)

The adaptor adapt comment only states s = z + t mod n. Tests require return 1 and a zero BE66(s) when that sum is 0, and return 0 with all 132 bytes zero when z equals n or the secret is zero. The header states none of those results.

### What is happening

This report is about libsecp521r1, not SHRINCS. The header states none of the three checks in test_verify.c, lines 1051-1072. When s is 0 mod n, the test requires return 1 and 66 zero bytes in BE66(s). When z is n, or the adaptor secret is zero, the test requires return 0 and all 132 output bytes set to zero. As modular reduction, that formula still yields a reduced s for both rejected inputs. Success at s = 0 and rejection both leave BE66(s) zero, and the header never says which return separates them. packed66(R) is zero in that success check, so the 132-byte buffer matches the failure output.

### Why it matters

A caller who follows only the header can accept z = n or a zero adaptor secret, or can treat an all-zero 132-byte output as a finished signature with s = 0.

## FND-289015 — Adaptor extract header omits verification requirement when adaptor point is null

- Severity: **informational** · Reviews: 4
- Full record: [FND-289015](https://shrincs.review/findings/FND-289015/)

The API comment on secp521r1_adaptor_extract (p521/include/secp521r1_schnorrsig.h lines 65-73) omits an explicit warning that passing adaptor_point == NULL skips the t * G == adaptor_point check and requires prior verification of both sig132 and presig132.

### What is happening

This is about the libsecp521r1 adaptor signature API documentation. The comment states that the point check runs only when adaptor_point is not NULL, but it does not explicitly warn callers what passing NULL means: the function skips verifying that the extracted scalar matches any adaptor point, and it does not verify the signature or pre-signature itself.

### Why it matters

A caller that passes NULL without first verifying both sig132 and presig132 receives a nonzero difference (s - z) mod n whenever the two nonce commitments match, with no guarantee that the extracted value is the real adaptor secret. The implementation itself is safe when used as intended, so this is an informational documentation omission.
