# Reproduction — Make precompute_ecmult_gen write its output atomically and report I/O errors

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/precompute_ecmult_gen.c`

## Cited source locations

- `p521/src/precompute_ecmult_gen.c:17-74` (`print_fe32, main`) — FND-114181

## Suggested fix for FND-114181

Write to a sibling temporary file, check `ferror(fp)`, `fflush(fp)`, and `fclose(fp)`, unlink the temp file and return non-zero on error, and replace `out_path` with `rename()` only after closing succeeds.
