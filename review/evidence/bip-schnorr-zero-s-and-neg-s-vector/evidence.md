# Recorded evidence — Clarify s = 0 in the P-521 Schnorr BIP and add an (r, n-s) negative vector

Question: Should the P-521 Schnorr BIP state that a zero s is accepted when the equation holds, and should the vector set include a row that rejects (r, n-s)?

## FND-191758 — bip-p521-schnorr lists s = 0 as invalid without noting a valid zero scalar cannot be constructed

- Severity: **informational** · Reviews: 4
- Full record: [FND-191758](https://shrincs.review/findings/FND-191758/)

bip-p521-schnorr.md L173 lists s = 0 as invalid while L158 explains only k = 0 cannot be constructed. L103 rejects only s >= n and L105 accepts s = 0 when R = -eP; valid s = 0 is a random-oracle fixed point (~2^521 trials). The public C header omits the scalar range; an internal comment states it.

### What is happening

This is about the P-521 Schnorr draft, not SHRINCS. The `s = 0` bullet is ambiguous: the vector is false only because it reuses a real nonce point while the equation with zero scalar would require `R = -eP`. A genuinely valid zero-scalar signature is a random-oracle fixed point costing about as much as finding the discrete logarithm, like a zero nonce, so no vector can contain one; the draft gives that explanation only for the nonce.

### Why it matters

An implementer skimming the invalid-case list could add a parser rule rejecting zero scalar. That would agree with every published vector and with the draft main rule, and diverge only on an input nobody can construct. The public C header likewise names only the 132-byte layout and does not state the scalar range `0 <= s < n`, although an internal source comment does.

## FND-333997 — No P-521 Schnorr vector rejects (r, n-s), so a verifier accepting both s forms passes all 23

- Severity: **informational** · Reviews: 2
- Full record: [FND-333997](https://shrincs.review/findings/FND-333997/)

All five valid bip-p521-schnorr rows have s <= n/2 and no invalid row changes a valid s to n-s. A verifier accepting sG=R+eP or (n-s)G=R+eP matches all 23 rows and a 26-case differential sample yet accepts (r,n-s) that step 6 rejects. Current reference and library verifiers reject it.

### What is happening

This concerns the published vectors, not the scheme's code. All five valid rows of test-vectors.csv have s at most n/2, and no invalid row replaces a valid row's s with n - s. A verifier that accepts s·G = R + e·P or (n - s)·G = R + e·P passes all 23 rows and a 26-case differential sample, yet accepts the (r, n - s) form line 105 rejects.

### Why it matters

A protocol that accepts both ECDSA s values under one P-521 key passes every published vector while admitting a second encoding of each signature. The reference verifier and libsecp521r1 reject it today.
