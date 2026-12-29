# Recorded evidence — Make precompute_ecmult_gen write its output atomically and report I/O errors

Question: Should precompute_ecmult_gen write to a temporary file, check for write and close errors, and rename it over the output only on success?

## FND-114181 — precompute_ecmult_gen truncates out_path in place and returns 0 on write or close errors

- Severity: **low** · Reviews: 3
- Full record: [FND-114181](https://shrincs.review/findings/FND-114181/)

In p521/src/precompute_ecmult_gen.c, main opens out_path directly with fopen(out_path, 'w') at line 45, ignores fprintf (30, 32, 34, 51-70) and fclose (72), and returns 0 at line 73. Interruption after line 45 can leave a partial file; write or close errors return 0 if line 73 runs.

### What is happening

A successful `fopen` in mode `"w"` truncates an existing regular file immediately before writing. Interruption after line 45 and before output completes can leave an empty file or a prefix in place of the prior table. An unchecked write or close error can leave incomplete output while returning `0` if execution reaches line 73.

### Why it matters

Yes, at low severity. This build-time tool handles only public generator points, not secrets or runtime inputs. An empty file breaks a link that requires `p521_ecmult_gen_prec_table`, and a prefix cut between `#if` (line 54) and `#endif` (line 70) leaves an unterminated preprocessor conditional rather than a silently valid wrong table. Still, destroying an existing source file and returning `0` on write or close errors harms build reliability.
