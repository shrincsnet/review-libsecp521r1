# Recorded evidence — Test that preallocated context creation performs no heap allocation

Question: Should the tests verify the README's zero-heap-allocation promise for caller-provided context memory?

## FND-327190 — P-521 tests do not check zero heap allocation for preallocated context creation

- Severity: **informational** · Reviews: 3
- Full record: [FND-327190](https://shrincs.review/findings/FND-327190/)

The README promises zero heap allocation when the caller provides context memory. The vector suite uses the allocating constructor. The link test supplies memory and checks for success, but neither counts allocations inside generator setup.

### What is happening

This concerns libsecp521r1. The verification suite creates a context through a function that allocates memory. The link test calls the preallocated function directly and checks that it succeeds. Neither checks how many allocations occur inside the call.

### Why it matters

A temporary allocation during generator setup could leave every vector unchanged and pass the link test. An embedded application without a heap relies on that call succeeding in the memory it supplies.
