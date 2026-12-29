# Recorded evidence — Add non-NULL argument checks to the internal keypair loader

Question: Should the internal keypair loader validate ctx, keypair and pk like its sibling entry points do?

## FND-322704 — secp521r1_keypair_load omits non-NULL checks its sibling entry points make

- Severity: **low** · Reviews: 2
- Full record: [FND-322704](https://shrincs.review/findings/FND-322704/)

The internal keypair loader dereferences ctx, keypair, and pk without the VERIFY_CHECK/ARG_CHECK guards used by its public siblings; all six current callers guard them, leaving a low-severity caller-only contract defect.

### What is happening

This is not a defect in SHRINCS itself but in the libsecp521r1 extrakeys implementation. secp521r1_keypair_load omits the non-NULL checks on ctx, keypair and the output point that its sibling entry points make before dereferencing the same kind of arguments; all six current callers enforce non-NULL today.

### Why it matters

A later caller in the same source tree that passes a null context, keypair or output point would dereference it inside the loader at lines 19 and 21-22 without the diagnosis its siblings provide, instead of failing through the documented check path. No current caller does so.
