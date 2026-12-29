# Recorded evidence — Wipe leftover secret scalars and chain codes in HD functions

Question: Should secp521r1_hd_derive_pub, secp521r1_hd_derive_priv at depth 255, and secp521r1_hd_xpub_parse wipe every secret-bearing stack temporary on all return paths, as the other HD functions already do?

## FND-120014 — secp521r1_hd_derive_pub clears its stream but not the tweak scalar (minus the parent key on one branch)

- Severity: **low** · Reviews: 3
- Full record: [FND-120014](https://shrincs.review/findings/FND-120014/)

In rbitcoin-org/libsecp521r1, secp521r1_hd_derive_pub clears the 130-byte stream but never clears the tweak scalar t taken from it. After every call the whole 72-byte scalar is on the stack. On the branch where the child is the point at infinity, that scalar equals minus the parent secret key.

### What is happening

This is not about SHRINCS; it is about the P-521 library libsecp521r1. `secp521r1_hd_derive_pub` clears `stream` but not `t`, so the value it just removed stays on the stack in scalar form after every call. Normally `t` can be recomputed from the parent extended public key. On the one rejecting branch (lines 239-243, child at infinity) `t` equals minus the parent secret key, and it is left there too.

### Why it matters

Hardly in practice. On the ordinary path nothing remains that the caller's inputs do not determine, and the rejecting branch cannot be reached by choosing inputs. It is a gap in the function's own clearing: the bytes are wiped, the same number is not.

## FND-127402 — Depth-255 secp521r1_hd_derive_priv leaves parent scalar words on the x86-64 stack

- Severity: **low** · Reviews: 2
- Full record: [FND-127402](https://shrincs.review/findings/FND-127402/)

On x86-64, clang at -O2 and -O3 for both field builds returns 0 from secp521r1_hd_derive_priv when the parent depth is 255 and zeroes the child, but three to six 64-bit words of the parent scalar remain on the stack after the scalar clear. A bad header leaves none.

### What is happening

This finding is about the libsecp521r1 port, not about SHRINCS itself. Apple clang 21 for x86-64 at -O2 and -O3, on both the 9x58 and 21x25 builds, returns 0 for a valid extended private key at depth 255 and zeroes the child, but three to six of the eight nonzero 64-bit words stay in the released stack. A mismatched private header, which returns before the load, leaves none. Depth 254, which reaches the later clears, also leaves none.

### Why it matters

The child is all zeros, so the caller does not receive the parent secret. The leftover words sit in the released stack until a later call overwrites them. A stack image taken before that can show several words of the parent scalar. The named-scalar wipe does not cover those copies, and no library test uses depth 255.

## FND-127629 — xpub_parse leaves an xpriv chaincode and scalar on the stack

- Severity: **low** · Reviews: 3
- Full record: [FND-127629](https://shrincs.review/findings/FND-127629/)

secp521r1_hd_xpub_parse copies 146 input bytes into stack temporary tmp and returns 0 on failure without secp256k1_memclear_explicit. An extended private key then leaves its chaincode and scalar in that frame; the private parser wipes them.

### What is happening

This is about libsecp521r1, not SHRINCS. An extended private key (kind byte 0x00) fails the public header check in `p521_hd_validate_xpub`. `secp521r1_hd_xpub_parse` returns 0 and the output is all zeros, but `tmp` still holds the chaincode and scalar because the copy runs before the check. clang `-O2`, and clang `-O1` with address and undefined sanitizers, both leave those 64 bytes immediately followed by the 66-byte scalar. `secp521r1_hd_xpriv_parse` does not. `p521/fuzz/fuzz_p521.c` lines 159 and 163 pass one buffer to both parsers.

### Why it matters

The caller already holds the serialized private key, and the function does not place it in the output. The leftover is a library stack frame the caller cannot wipe. A normal return does not reveal the scalar. The private parser still wipes this temporary.
