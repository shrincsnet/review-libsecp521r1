# Recorded evidence — Document and test failure-output behavior for secret-key functions

Question: Should every secret-key function have documented, tested output behavior on invalid keys and failing tweaks, and should the constant-time harness cover more carry-chain cases?

## FND-126140 — A zeroed-output check fails only for ecdh and ellsq_xdh on an invalid secret

- Severity: **informational** · Reviews: 3
- Full record: [FND-126140](https://shrincs.review/findings/FND-126140/)

On secret 0, n, and 66 0xff bytes, secp521r1_ecdh and secp521r1_ellsq_xdh return 0 after writing the 32-byte hash of scalar one. Every other output in the ctime_tests.c bad-key loop is cleared. No header states one rule.

### What is happening

This is about libsecp521r1, not about SHRINCS. That zero check passes for every other output in the loop, including `secp521r1_keypair_create`, and fails for `secp521r1_ecdh` and `secp521r1_ellsq_xdh`. On secret 0, exact n, and 66 `0xff` bytes, each writes 32 bytes equal to the same call with secret 1, then returns 0. A `hashfp` that returns 0 before writing leaves the buffer untouched. Object outputs are cleared. The two hash functions keep the hash. The library has no single rule.

### Why it matters

Copying the signature checks would reject `secp521r1_ecdh` and `secp521r1_ellsq_xdh` and pass on the rest, so the omissions are separate. The 32 bytes are a hash of the peer point times one. A caller that reads an output after a 0 return cannot assume one buffer state for every function in the loop.

## FND-157416 — No test checks invalid secret keys or failure zeroing for seckey negate, tweak_add, or tweak_mul

- Severity: **informational** · Reviews: 2
- Full record: [FND-157416](https://shrincs.review/findings/FND-157416/)

In rbitcoin-org/libsecp521r1, ctime_tests.c section 10 omits seckey_negate, seckey_tweak_add, and seckey_tweak_mul, and no test anywhere passes invalid seckeys to tweak_add/tweak_mul or asserts zeroed 66-byte output on failure, leaving p521_impl.h L678 and L721 cmov zeroing untested.

### What is happening

This finding is about the external P-521 library `rbitcoin-org/libsecp521r1`, not SHRINCS. Both test programs omit negative coverage for `secp521r1_ec_seckey_negate`, `secp521r1_ec_seckey_tweak_add`, and `secp521r1_ec_seckey_tweak_mul` (`p521/src/p521_impl.h`, lines 630 to 726): section 10 of `ctime_tests.c` omits all three, no test passes an invalid secret key to either tweak function, and no test checks 66 zero output bytes on failure.

### Why it matters

Yes, as a regression-coverage defect. The current C code rejects invalid keys, out-of-range tweaks, zero multiplicative tweaks, and zero-sum additive tweaks without secret branches and zeroes `seckey66` via `p521_scalar_cmov`. Deleting that move at line 678 or 721 leaves original or key-derived bytes in `seckey66` on a zero return while every test still passes.

## FND-210143 — cadd_bit harness omits secret-limb carry chain and misses lower-limb dependence

- Severity: **informational** · Reviews: 3
- Full record: [FND-210143](https://shrincs.review/findings/FND-210143/)

The ctime harness calls cadd_bit with public r=1, bit 130, leaving only flag secret. A secret r=2^512-1, bit 0 case passes Valgrind with d[0..7]=0,d[8]=1 and catches wrong carry propagation and lower-limb dependence that the current call misses.

### What is happening

The call gives cadd_bit no secret scalar limb and no carry crosses into limb 3. A wrong implementation that propagates the carry through only one limb still passes every existing cadd_bit check in p521/src/tests.c, because every existing call starts from zero and adds one bit without carrying. It also passes the current constant-time call, which never checks the result. Adding a secret r=2^512-1 at bit 0 with a secret flag passes the pinned code under Valgrind with d[0..7]=0 and d[8]=1, and catches both the truncated carry and a branch or address indexed by a lower secret limb.

### Why it matters

The constant-time harness is the regression check for secret-dependent branches and memory accesses. Leaving cadd_bit on a public scalar with no carry leaves the long carry chain and its lower secret limbs outside that check, so a later change that breaks the carry or leaks a lower limb passes the suite.
