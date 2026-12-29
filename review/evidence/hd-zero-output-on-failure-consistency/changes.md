# Changes and sources — Zero outputs on every failure path in hd_key_id and the HD serializers

hd_key_id returns 0 without zeroing out32 when pubkey_load rejects the key. xpub_serialize runs its ARG_CHECKs before any memset, so with a returning illegal callback and a NULL xpub it leaves the caller's 146 bytes stale. The fix makes both clear their output first, in line with hd_xpub_pubkey.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/hd/main_impl.h` | Clear out32 in hd_key_id and out146 in the xpub/xpriv serializers before any later argument or validation check can return 0. | [FND-118600](https://shrincs.review/findings/FND-118600/) · [FND-137626](https://shrincs.review/findings/FND-137626/) |
| `p521/src/test_verify.c` | Add a test that pre-fills outputs with sentinel bytes and checks they are zeroed on rejected pubkeys and NULL arguments under a returning illegal callback. | [FND-118600](https://shrincs.review/findings/FND-118600/) · [FND-137626](https://shrincs.review/findings/FND-137626/) |