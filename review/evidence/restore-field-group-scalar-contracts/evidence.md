# Recorded evidence — Restore function contracts in the port's field, group and scalar headers

Question: Should the port's internal headers carry the function contracts and preconditions that upstream documents?

## FND-352735 — The port's field.h drops all 29 function contracts upstream documents, magnitude bounds included

- Severity: **informational** · Reviews: 2
- Full record: [FND-352735](https://shrincs.review/findings/FND-352735/)

p521/src/field.h declares 34 functions with no comment, where upstream src/field.h at the base 813a75e, in the same tree, documents the 29 shared ones, input magnitudes included. Past the unstated bound of 8, fe_sqr and fe_mul return wrong values silently in normal builds, from magnitude 9 on 9x58.

### What is happening

This is about the libsecp521r1 library, not SHRINCS itself. Its field header has no description above any of its 34
operations, so these input rules are stated nowhere a reader of the header would look. Squaring and multiplying
elements one step past the unstated limit gave wrong results on the default 64-bit build and reported nothing,
unless built with internal checks on.

### Why it matters

Only for someone writing or reviewing code against these functions. The library's own callers stay within the limit,
and upstream's descriptions are still in the repository for anyone who knows to look there.

## FND-351033 — The port's group.h and scalar.h state none of the 59 contracts upstream gives the functions both declare

- Severity: **informational** · Reviews: 3
- Full record: [FND-351033](https://shrincs.review/findings/FND-351033/)

p521/src/group.h declares 40 functions with no comment and scalar.h 26, 2 with one, where upstream src/group.h and scalar.h at the base 813a75e, in the same tree, document all 40 and the 19 shared. Two dropped preconditions, bzinv = 1/Z and b not infinity, give wrong sums silently when broken.

### What is happening

This is about the libsecp521r1 library, not SHRINCS itself. Its group.h has no description above any of its 40 functions, and its scalar.h has none for the 19 it
shares with upstream. Upstream's descriptions, in the same repository under src/, include the conditions the
inputs must meet. Two of those conditions were broken on purpose here: the code gave a wrong point and reported
nothing, unless built with its internal checks on, and for one of the two not even then.

### Why it matters

Only for someone writing or reviewing code against these functions. The library's own callers meet the
conditions, and the upstream descriptions still exist for anyone who knows to look there; the port's own headers
do not point to them.
