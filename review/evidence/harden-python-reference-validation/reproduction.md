# Reproduction — Add input validation to the Python reference implementation

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/tools/reference.py`

## Cited source locations

- `p521/tools/reference.py:304-312` (`hd_child_priv`) — FND-120800
- `p521/src/modules/hd/main_impl.h:82-93` (`p521_hd_validate_xpriv`) — FND-120800
- `p521/src/scalar_impl.h:226-233` (`p521_scalar_set_b66_seckey`) — FND-120800
- `p521/src/modules/schnorrsig/main_impl.h:109-115` (`secp521r1_schnorrsig_verify`) — FND-120800
- `p521/src/testdata/roasbeef_vectors.h:100-106` (`p521_rv_shake_shareB`) — FND-120800
- `p521/tools/reference.py:90-106` (`be66 and encode_packed`) — FND-120951
- `p521/tools/reference.py:230-245` (`adaptor_presign`) — FND-120951
- `p521/src/eckey_impl.h:41-53` (`p521_eckey_pubkey_serialize_packed`) — FND-120951
- `p521/src/scalar_impl.h:242-250` (`p521_scalar_get_b66`) — FND-120951
- `p521/src/field_9x58_impl.h:274-284` (`p521_fe_impl_get_bytes`) — FND-120951
- `p521/tools/reference.py:397-410` (`load_kv`) — FND-120093
- `p521/vectors/roasbeef_packed66/shake256.txt:1-12` (`shake256.txt vector entries`) — FND-120093
- `p521/tools/reference.py:170-179` (`derive encoding tag with tag.encode('ascii')`) — FND-154203
- `p521/src/shake256_impl.h:131-141` (`p521_shake256_v4_init framing arbitrary raw tag bytes`) — FND-154203
- `p521/src/p521_impl.h:787-798` (`secp521r1_tagged_shake256 public raw-byte tag entry point`) — FND-154203

## Suggested fix for FND-120800

Add `if not (1 <= d < N): raise ValueError("secret key out of range")` at the start of `hd_child_priv`, validate `len(cc) == 64` and `0 <= index < (1 << 32)`, and replace the bare `assert child_d != 0` with an explicit exception.

## Suggested fix for FND-120951

Enforce `0 <= x < (1 << 521)` (or canonical `< P` / `< N` in typed wrappers) inside `be66`, check `is_on_curve(pt)` inside `encode_packed` and `adaptor_presign`, and raise `ValueError` on invalid points.

## Suggested fix for FND-120093

In `load_kv`, assert `k not in kv` before inserting each key, require exactly two single-space-separated fields (`parts = line.split(" ")`, `assert len(parts) == 2`), and validate that `v` contains only hexadecimal digits (`re.fullmatch(r"[0-9a-fA-F]+", v)` and even length) before calling `bytes.fromhex(v)`.

## Suggested fix for FND-154203

Accept `Union[str, bytes]` in `p521/tools/reference.py` `derive` (passing `bytes` directly and encoding `str` as UTF-8), or document in `secp521r1.h` that `tag` in `secp521r1_tagged_shake256` is restricted to ASCII and enforce it consistently.
