# Changes and sources — Make precompute_ecmult_gen write its output atomically and report I/O errors

The tool truncates out_path in place, ignores fprintf and fclose errors, and can return 0 after a failed write. An interruption or I/O failure can leave a partial generated table that looks valid. Write to a sibling temp file, check for errors, and only then rename it into place.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/precompute_ecmult_gen.c` | Write output to a temporary file, check ferror/fflush/fclose, remove the temp file and return 1 on failure, and rename over out_path only on success so the existing table is never truncated or left partial. | [FND-114181](https://shrincs.review/findings/FND-114181/) |