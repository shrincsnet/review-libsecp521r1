# Recorded evidence — Copy HD inputs into locals before clearing outputs

Question: Should the HD parse, conversion and seckey functions copy and validate their input into a local buffer before clearing the output, so a partly overlapping output buffer cannot corrupt the input and still return success?

## FND-119281 — secp521r1_hd_xpriv_seckey returns 1 with a truncated secret key when seckey66 starts inside the xpriv

- Severity: **low** · Reviews: 3
- Full record: [FND-119281](https://shrincs.review/findings/FND-119281/)

In libsecp521r1's HD module, secp521r1_hd_xpriv_seckey clears seckey66 before validating the xpriv. If seckey66 starts 15 to 79 bytes into the xpriv, only the high scalar bytes are cleared, validation passes, and the call returns 1 with the low bytes of the key (one byte at offset 79).

### What is happening

This finding is about the libsecp521r1 port, not about SHRINCS itself. In hd/main_impl.h the function clears seckey66 at line 262, validates the key at line 264, then copies the stored scalar at line 270. If seckey66 starts 15 to 79 bytes into the key's array, the clear wipes only the high bytes of the stored scalar. The shortened scalar is still nonzero and below the group order, so validation passes, the copy runs between overlapping ranges, and the call returns 1. The secret handed back keeps only the low bytes: 16 bytes at offset 64, one byte at offset 79.

### Why it matters

Only for callers who place the output inside the key, which is unusual. For them the call reports success with a different, possibly tiny secret key that may then sign or derive, and the stored key is destroyed. Exact overlap at offset 80 still refuses.

## FND-121213 — hd_xpriv_parse clears a shifted scalar suffix and returns 1 with a different xpriv

- Severity: **low** · Reviews: 3
- Full record: [FND-121213](https://shrincs.review/findings/FND-121213/)

secp521r1_hd_xpriv_parse clears its output before copying in146. With output at offset +100 from the input in one allocation, the header and 20 high scalar bytes survive, 46 low bytes become zero, and a scalar with a nonzero surviving prefix validates and returns 1 with a different xpriv.

### What is happening

This finding is about the libsecp521r1 port, not SHRINCS itself. The parser clears the output before copying the input. At offset +100 in a shared allocation, the header and first 20 scalar bytes survive while the last 46 become zero. If the surviving prefix is nonzero, validation succeeds and the function returns 1 with a different extended private key.

### Why it matters

Ordinary disjoint parsing is unaffected. A caller reusing a 246-byte union or workspace can receive success and a valid but unintended private key. Small scalars whose first 20 bytes are zero instead fail closed, so the nonzero prefix condition matters.

## FND-121216 — hd_xpub_from_xpriv clears a shifted scalar suffix and returns 1 with a different xpub

- Severity: **low** · Reviews: 4
- Full record: [FND-121216](https://shrincs.review/findings/FND-121216/)

secp521r1_hd_xpub_from_xpriv clears xpub before validating xpriv. With xpub at +100 from xpriv in one allocation, 46 low scalar bytes become zero. A nonzero surviving prefix validates, and the function returns 1 with an xpub derived from the altered secret.

### What is happening

This finding is about the libsecp521r1 port, not SHRINCS itself. The function clears the 146-byte output before validating the input. At offset +100 in a shared raw allocation, the final 46 scalar bytes become zero while the header and high 20 scalar bytes survive. A nonzero surviving prefix validates, and the function returns 1 with an xpub derived from that altered scalar.

### Why it matters

Separately typed objects are unaffected. A caller using a padded union or raw workspace can receive a valid but wrong public key while the input private key is silently changed. The following metadata copy is disjoint, so the result does not depend on overlapping-copy undefined behaviour.

## FND-121219 — hd_xpub_parse clears a shifted packed key and returns 1 with (0, +sqrt(b))

- Severity: **low** · Reviews: 3
- Full record: [FND-121219](https://shrincs.review/findings/FND-121219/)

secp521r1_hd_xpub_parse clears its output before copying in146. With output at +80 from the input, the 80-byte header and metadata survive while all 66 packed-key bytes become zero. That all-zero packed key is a valid curve point, so parsing returns 1 with a fixed wrong xpub.

### What is happening

This finding is about the libsecp521r1 port, not SHRINCS itself. The parser clears its output before copying the input. At offset +80 in a shared allocation, the header and metadata survive but the packed key becomes 66 zero bytes. In this library, that is a valid encoding of a fixed curve point, so the function returns 1 with the wrong xpub.

### Why it matters

Normal disjoint calls are unaffected. A caller using a 226-byte padded union or workspace can receive success with a fixed public key it did not supply. Even malformed original key bytes are replaced by an encoding that validates.

## FND-154100 — secp521r1_hd_xpub_from_xpriv zeroes overlapping xpub before validating xpriv, returning 1 with wrong key

- Severity: **low** · Reviews: 3
- Full record: [FND-154100](https://shrincs.review/findings/FND-154100/)

In rbitcoin-org/libsecp521r1, secp521r1_hd_xpub_from_xpriv runs memset(xpub, 0, 146) at line 117 before validating xpriv at line 120. When xpub starts at xpriv->data + k (k in 81..145), only low scalar bytes are zeroed, validation succeeds, and it returns 1 with the truncated scalar's public key.

### What is happening

This finding concerns the `rbitcoin-org/libsecp521r1` C library rather than SHRINCS itself. When `xpub` starts at `xpriv->data + k` for any offset `k` from 81 to 145 inside a shared buffer, the line 117 `memset` clears only the low `146 - k` bytes of the private scalar while leaving the header and high scalar bytes intact. Whenever any high scalar byte is nonzero, validation accepts the truncated scalar and the call silently returns `1` with an extended public key for the wrong, shortened secret key.

### Why it matters

Disjoint callers are unaffected and no secret is disclosed externally. However, failing open with return value `1` on an overlapping buffer silently derives addresses for a truncated, mismatched private key (which at `k = 81` can collapse to a single fixed scalar `2^520`) while corrupting the caller's `xpriv` in place.
