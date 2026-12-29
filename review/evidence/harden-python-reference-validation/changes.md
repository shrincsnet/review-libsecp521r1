# Changes and sources — Add input validation to the Python reference implementation

The reference script accepts zero or overflow secret keys in hd_child_priv, values >= P in be66/encode_packed/adaptor_presign, and silently overwrites duplicate vector keys in load_kv. derive also fails on non-ASCII tags while the C code takes raw bytes. This PR makes the reference script's behaviour match C.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/reference.py` | hd_child_priv now rejects out-of-range parent keys, wrong-length chain codes and out-of-range indices, and raises ValueError instead of asserting on a zero child key. | [FND-120800](https://shrincs.review/findings/FND-120800/) |
| `p521/tools/reference.py` | be66 enforces 0 <= x < 2^521, and encode_packed and adaptor_presign reject off-curve or non-canonical points, so reserved bits and the parity bit can no longer be aliased. | [FND-120951](https://shrincs.review/findings/FND-120951/) |
| `p521/tools/reference.py` | load_kv requires exactly two single-space-separated fields, rejects duplicate keys and validates the value as strict hex before decoding. | [FND-120093](https://shrincs.review/findings/FND-120093/) |
| `p521/tools/reference.py` | derive accepts str or bytes tags (bytes passed through, str encoded as UTF-8), matching the C API that takes raw tag bytes. | [FND-154203](https://shrincs.review/findings/FND-154203/) |