# Recorded evidence — Do not abort recipient_scan_outputs when spend_pubkey + t_k*G is infinity

Question: Should recipient_scan_outputs skip the unlabeled match instead of returning 0 and wiping found_outputs when unlabeled_spend_pubkey + t_k*G is the point at infinity?

## FND-161291 — recipient_scan_outputs aborts and wipes matched outputs on spend_pubkey + t_k*G == O

- Severity: **low** · Reviews: 3
- Full record: [FND-161291](https://shrincs.review/findings/FND-161291/)

In rbitcoin-org/libsecp521r1 silentpayments/main_impl.h, recipient_scan_outputs aborts with return 0 and wipes matched found_outputs when unlabeled_spend_pubkey + t_k*G is infinity, missing valid labeled outputs and wiping prior unlabeled matches.

### What is happening

At lines 627-633, `secp521r1_silentpayments_recipient_scan_outputs` computes `B_spend + t_k*G` before scanning `tx_outputs` or calling `label_lookup`. If that sum is infinity, it wipes all prior `found_outputs[0..k-1]` and returns `0`. Thus: (1) a labeled address `B_m = B_spend + L_m` yields finite `P_0 = L_m` where the sender returns `1`, yet the scanner returns `0` without checking labels; and (2) when `B_spend == -t_1*G`, a valid unlabeled `k = 0` match is wiped during the `k = 1` probe whenever an unrelated second output exists.

### Why it matters

Yes, at `low` severity. Random spend keys hit `B_spend == -t_k*G` with negligible probability (`~2^-521`), so there is no practical cryptographic break, but `t_k` is independent of `B_spend`, making this divergence and contract violation deterministically reproducible via the public API.
