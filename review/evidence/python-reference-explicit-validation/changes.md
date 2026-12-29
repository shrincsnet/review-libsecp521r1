# Changes and sources — Replace bare assert with explicit exceptions in the Python reference

The reference implementation uses bare assert for participant decoding, hardened-index rejection, seed length and aux32 length. Under python3 -O these checks are stripped. The PR replaces them with explicit raises.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/tools/reference.py` | Replaced bare asserts in schnorr_mask_secret, musig_keyagg, hd_master, hd_child_priv and hd_child_pub with explicit ValueError raises, and added rejection checks to check_all(). | [FND-306681](https://shrincs.review/findings/FND-306681/) |