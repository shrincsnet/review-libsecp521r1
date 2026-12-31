# Changes and sources — Document the SHAKE256 framing source in UPSTREAM.md

UPSTREAM.md points both hash rows to SHA-256 files, so a rebase check using only those files would miss the SHAKE256 framing rule and the related master test vector. Add a note under the two rows separating the shared structure from the hash algorithm and pointing to the libp521/v4 source credited in p521/README.md.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/UPSTREAM.md` | Added a note after the adapted-files table separating the structure shared with the SHA-256 files from the SHAKE256 framing and master example taken from libp521/v4, and asked rebasers to check both. | [FND-164250](https://shrincs.review/findings/FND-164250/) |