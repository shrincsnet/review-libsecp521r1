# Recorded evidence — Add field test guarding the top-limb term of 21x25 normalize

Question: Should run_field_tests include deterministic values that fail if the top-limb term of the 21x25 normalize p test is removed?

## FND-349006 — No pinned test guards the top-limb term of the 21x25 normalize p test; removing it passes make check-tests

- Severity: **informational** · Reviews: 3
- Full record: [FND-349006](https://shrincs.review/findings/FND-349006/)

At libsecp521r1 5576d1da, removing the top-limb term from the 21x25 normalize p test (field_21x25_impl.h L56) passes make check-tests, though the mutant subtracts p from values with 500 low one bits and the top limb below P521_FE_TOPM. The other 15 terms are caught.

### What is happening

Both terms are needed. Without the top-limb term, a value whose lower limbs are all P521_FE_M but whose top limb is smaller is below p, yet normalize subtracts p from it. No pinned test makes such a value at the pinned counts on the 21x25 field: the mutant passes make check-tests twice, and is caught only at 16 times those counts. The same term in the 9x58 field is caught, and so are the other fourteen equality terms of the p tests and zero tests.

### Why it matters

The pinned code is right, so no user is affected. But the 21x25 field is the default on 32-bit targets, and an edit that broke this term would pass the suite the Makefile calls every test. That cost is argued, not run.
