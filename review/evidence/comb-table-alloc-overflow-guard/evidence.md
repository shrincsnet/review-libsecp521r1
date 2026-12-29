# Recorded evidence — Guard comb-table allocation size against size_t overflow

Question: Should the comb-table allocation check for multiplication overflow before multiplying by sizeof(p521_gej) on 32-bit size_t targets?

## FND-129939 — Comb-table allocation wraps to zero on 32-bit size_t for valid parameters

- Severity: **low** · Reviews: 3
- Full record: [FND-129939](https://shrincs.review/findings/FND-129939/)

In libsecp521r1, comb-table allocation multiplies total by sizeof(p521_gej) without an overflow guard. On 32-bit size_t targets (256-byte p521_gej), teeth=6 and blocks=524288 wrap the request to 0 bytes, causing an out-of-bounds write and refuting the universal no-wrap claim.

### What is happening

On 32-bit platforms where the size type is 32 bits wide, the library selects the 64-bit wide-multiplication backend, making each Jacobian group element 256 bytes without verification fields. The table allocator multiplies the total element count by this element size without checking for overflow. With six teeth (32 points) and 524,288 blocks, the total is 16,777,216 elements. Multiplying by 256 produces 4,294,967,296 bytes, which wraps to zero modulo 2^32. If malloc returns a non-null pointer for zero bytes, the first write overflows the buffer.

### Why it matters

Shipped default and exhaustive configurations remain safe, so standard builds are unaffected. However, custom 32-bit builds overriding the block count can trigger a 256-byte heap buffer overflow, and the universal safety claim is mathematically false.
