# Changes and sources — Fix reference.py self-checks and complete vector coverage

check_all checks only 6 of 12 shake256.txt entries and none of hd.txt, yet reports that all vectors match. Its N*G == infinity assertion is vacuous because point_mul reduces N mod N first. Fix both so the self-check does what its status line claims.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/reference.py` | Replace the vacuous point_mul(G, N) assertion with (N-1)*G + G being infinity, since point_mul reduces mod N first. | [FND-354463](https://shrincs.review/findings/FND-354463/) |
| `p521/tools/reference.py` | Check the six MuSig2 entries of shake256.txt against recomputed sessions and add a full hd.txt check (input, stream, scalar, id linkage, 146-byte private/public); make the final status line match what is checked. | [FND-154124](https://shrincs.review/findings/FND-154124/) |