# Recorded evidence — Fix reference.py self-checks and complete vector coverage

Question: Should reference.py check_all verify every shake256 and hd vector and use a meaningful N*G check?

## FND-154124 — reference.py check_all omits 6 of 12 shake256.txt entries and all 18 hd.txt entries

- Severity: **informational** · Reviews: 3
- Full record: [FND-154124](https://shrincs.review/findings/FND-154124/)

In rbitcoin-org/libsecp521r1 p521/tools/reference.py (lines 409-490), check_all checks only 6 of the 12 entries in shake256.txt and never opens hd.txt (0 of 18 entries), even though its final status line claims all HD and Roasbeef packed66 vectors match bit-for-bit.

### What is happening

This finding is about `libsecp521r1`'s Python reference vector checker rather than SHRINCS itself. `check_all` validates only 6 of the 12 entries in `shake256.txt` (`master`, `hardened`, `normal`, `normalPub`, `public`, `signature`), skipping `aggregate`, `nonceA`, `nonceB`, `shareA`, `shareB`, and `combined`. Worse, `check_all` never opens `hd.txt` at all, leaving all 18 `hd.txt` entries (`hd/master.*`, `hd/hardened.*`, and `hd/normal.*`, including `id`, `stream`, `scalar`, and 146-byte `private`/`public` encodings) completely unchecked.

### Why it matters

Corrupting any of the 18 `hd.txt` vectors or the 6 unchecked `shake256.txt` entries leaves `reference.py` passing with a success banner claiming every HD and Roasbeef vector matched bit-for-bit, weakening independent Python-vs-C cross-validation.

## FND-354463 — reference.py's self-check that N times G is infinity reduces N mod N first, so it passes for any nonzero N

- Severity: **informational** · Reviews: 3
- Full record: [FND-354463](https://shrincs.review/findings/FND-354463/)

In libsecp521r1's reference.py, check_all asserts point_mul(G, N) is None, but point_mul first does k = k % N, so the product is never computed and the assertion holds for every nonzero N. The pinned N itself is correct: it matches the P-521 order digit for digit, and an unreduced N*G is infinity.

### What is happening

This is about the libsecp521r1 library, not SHRINCS itself. `point_mul` begins with `k = k % N` (line 76). When `k` is `N`, that gives 0, the loop does nothing, and the function returns `None`. The assertion therefore holds for any nonzero `N`. It never tests that `N` times `G` is infinity.

### Why it matters

The value of `N` is correct today, so no result changes. The gap concerns later edits: a mistyped `N` would pass this line. If the vector directory is missing, the script then reports that its curve self-checks passed, having tested only the bit length of `N`. Other checks can still notice: `verify_safegcd_bound.py` compares the header with its own copy of the order (line 347), and the C tests use fixed vectors.
