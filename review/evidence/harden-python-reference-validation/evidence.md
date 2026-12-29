# Recorded evidence — Add input validation to the Python reference implementation

Question: Should p521/tools/reference.py reject out-of-range or invalid inputs the way the C code does, and accept raw-byte tags in derive?

## FND-120800 — Python reference hd_child_priv accepts zero and overflow parent scalars

- Severity: **informational** · Reviews: 3
- Full record: [FND-120800](https://shrincs.review/findings/FND-120800/)

In libsecp521r1's p521/tools/reference.py, hd_child_priv never checks 1 <= d < N, silently deriving child keys for d = 0 and d = N on hardened paths and d = N + 1 on normal paths, diverging from C secp521r1_hd_derive_priv and refuting a record claiming hd_child_priv is absent.

### What is happening

This finding is about `libsecp521r1`'s Python reference script (`p521/tools/reference.py`) and an earlier review note about it. Unlike `schnorr_sign` (lines 200-202) and `adaptor_presign` (lines 230-232), `hd_child_priv` never checks `1 <= d < N`. For hardened indices with `d = 0` or `d = N`, `be66(d)` succeeds and `hd_child_priv` silently returns a derived child secret key. For normal indices with `d = N + 1`, `point_mul(G, N + 1)` equals `G` and derivation likewise succeeds. A prior review note missed this by falsely claiming `hd_child_priv` does not exist in the repository.

### Why it matters

The production C library rejects `d = 0` and `d >= n`, so C wallets are unaffected. However, differential tests built on `reference.py` disagree with C on invalid parent scalars, and the prior note misreported the repository contents.

## FND-120951 — Python reference be66, encode_packed, and adaptor_presign accept x >= P and bit-527 inputs

- Severity: **informational** · Reviews: 3
- Full record: [FND-120951](https://shrincs.review/findings/FND-120951/)

In libsecp521r1's p521/tools/reference.py, be66 (L90-91) and encode_packed (L98-106) lack range and curve checks, letting x >= P set reserved byte-0 bits or alias bit-527 into y-parity; adaptor_presign (L230-245) exposes this to return 132-byte presignatures for off-curve and x >= P points.

### What is happening

This finding is about `libsecp521r1`'s Python reference script (`p521/tools/reference.py`), not the C library. Because `be66` and `encode_packed` never verify `0 <= x < P` or `is_on_curve(pt)`, out-of-range 528-bit values populate reserved bits `6..1` of byte 0 (`be66(2^521)` emits `0x02`) and bit 527 aliases into the `y`-parity bit (`encode_packed((2^527, 0))` emits `0x80` followed by 65 zero bytes, colliding with the valid curve point `(0, P - sqrt(B))`). Through `adaptor_presign`, off-curve `(1, 1)`, non-canonical `(P, 0)`, and `(2^527, 0)` all silently produce 132-byte presignatures, whereas C rejects them.

### Why it matters

Production C serializers enforce canonical `< p` and `< n` outputs with zero spare bits and reject invalid adaptor points. However, differential harnesses or vector scripts using `reference.py` silently accept malformed 528-bit coordinates and off-curve adaptor points that C rejects.

## FND-120093 — reference.py load_kv silently overwrites duplicate vector keys and accepts whitespace in hex

- Severity: **informational** · Reviews: 3
- Full record: [FND-120093](https://shrincs.review/findings/FND-120093/)

At p521/tools/reference.py:397-406, load_kv parses key/hex lines via line.split(' ', 1) and kv[k] = bytes.fromhex(v). Duplicate keys silently overwrite earlier vectors without error, and bytes.fromhex silently ignores internal spaces or tabs inside hex values rather than rejecting them.

### What is happening

This concerns the libsecp521r1 Python reference verifier `p521/tools/reference.py`, not the SHRINCS scheme itself. `load_kv` has two silent acceptance weaknesses on malformed or edited vector files. First, `kv[k] = bytes.fromhex(v)` does not check whether `k` is already present in `kv`, so a duplicate key in `shake256.txt` or `adaptor.txt` silently overwrites the earlier vector without raising an error. Second, Python's `bytes.fromhex(v)` ignores all ASCII whitespace, so lines with extra spaces after the key or internal spaces and tabs inside the hex payload are silently parsed into bytes instead of failing. By contrast, odd-length hex, non-hex characters, and spaceless lines do raise `ValueError`.

### Why it matters

Yes, at informational severity. All six currently vendored vector files have unique keys and contiguous hex (and CI verifies their SHA-256 hashes before running `reference.py`), so the pinned corpus is unaffected. However, a contributor editing or extending local vector files could accidentally duplicate a key or introduce whitespace inside a hex string and see `check_all` pass silently.

## FND-154203 — reference.py derive raises UnicodeEncodeError on non-ASCII tags while C v4_init accepts raw bytes

- Severity: **low** · Reviews: 3
- Full record: [FND-154203](https://shrincs.review/findings/FND-154203/)

In rbitcoin-org/libsecp521r1, p521/tools/reference.py derive (line 175) encodes tag via tag.encode('ascii'), raising UnicodeEncodeError on any non-ASCII tag (or AttributeError on bytes), whereas C p521_shake256_v4_init and secp521r1_tagged_shake256 accept arbitrary raw tag bytes.

### What is happening

This finding is about `libsecp521r1`'s Python reference model versus its C API rather than SHRINCS itself. At line 175 of `p521/tools/reference.py`, `derive` encodes `tag` with `tag.encode("ascii")`, raising `UnicodeEncodeError` on any non-ASCII string tag and `AttributeError` if given raw `bytes`. By contrast, C `p521_shake256_v4_init` and `secp521r1_tagged_shake256` accept any raw byte string, including bytes `0x80`–`0xff`.

### Why it matters

Built-in protocol tags (`schnorr/nonce`, `hd/master`, `sp/inputs`, and similar) are all ASCII, so standard protocol vectors match. However, `secp521r1_tagged_shake256` is a general public API taking raw `unsigned char *tag`; differential tests passing non-ASCII or arbitrary binary tags crash in `reference.py` instead of matching C behavior.
