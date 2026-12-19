# Recorded evidence — Allow scan_outputs with a label_context but no label_lookup

Question: Should silentpayments scan_outputs accept a non-NULL label_context with a NULL label_lookup, as its header documents?

## FND-110840 — silentpayments scan_outputs treats non-NULL label_context with NULL label_lookup as illegal

- Severity: **low** · Reviews: 3
- Full record: [FND-110840](https://shrincs.review/findings/FND-110840/)

Pinned scan_outputs documents label_lookup and label_context as independently optional, but lines 560-562 call ARG_CHECK(label_lookup != NULL) whenever label_context is non-NULL. With the default illegal_callback this aborts on a documented legal call instead of scanning without labels.

### What is happening

`p521/src/modules/silentpayments/main_impl.h` lines 560-562 introduce an undocumented restriction: whenever `label_context` is non-NULL, they assert that `label_lookup` is non-NULL. Failing that assertion invokes the context's illegal callback through `ARG_CHECK` (`p521/src/p521_impl.h` lines 40-45). The default illegal callback calls `abort()` (`src/util.h` lines 109-113). A caller that passes a non-NULL `label_context` while disabling labels with `label_lookup == NULL` therefore triggers the illegal-argument path, even though both arguments are documented as optional and `label_context` is unused when the callback is NULL (`main_impl.h` lines 653-675). With the default callback the call aborts; with a non-aborting callback it returns 0 before checking `prevouts_summary`.

### Why it matters

No cryptographic or consensus property breaks. The problem is an API-contract deviation with a denial-of-service/misuse consequence: a legal documented call aborts a process, or fails, instead of scanning with labels disabled. This calibrates as low.
