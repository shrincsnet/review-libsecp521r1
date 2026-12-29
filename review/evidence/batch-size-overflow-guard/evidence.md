# Recorded evidence — Guard Strauss batch point count against 32-bit size_t overflow

Question: Should p521_ecmult_strauss_batch bound its chunk count by SIZE_MAX divided by the per-point table size?

## FND-134535 — P521_ECMULT_MAX_POINTS_PER_BATCH allows 32-bit size_t overflow in p521_ecmult_strauss_batch

- Severity: **low** · Reviews: 3
- Full record: [FND-134535](https://shrincs.review/findings/FND-134535/)

At PIN-EXT-ext-libsecp521r1 (5576d1da), P521_ECMULT_MAX_POINTS_PER_BATCH (5,000,000) allows 32-bit size_t wraparound in chunk * 16 * sizeof(p521_ge) (13.76 GB > 2^32-1); mitigated today only by p521_strauss_max_points in its sole caller.

### What is happening

On 32-bit targets, five million points does not stop the table byte count from wrapping around four gigabytes. With default window width six, each point needs sixteen affine entries of at least 172 bytes, or 2,752 bytes per point. Five million times 2,752 is 13.76 billion bytes, so any chunk count from 1,560,672 upward wraps modulo two to the thirty-second power. The digit array product stays under four gigabytes, and 64-bit targets do not wrap.

### Why it matters

If called with an oversized chunk count on a 32-bit build, the wrapped size allocates an undersized scratch buffer and the loop writes out of bounds. Today the helper is file-local and its only caller caps the chunk using available scratch divided by full per-point bytes (at most 1,215,327 on 32-bit), so the defect breaks defense-in-depth rather than being directly reachable.
