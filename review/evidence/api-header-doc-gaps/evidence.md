# Recorded evidence — Fix public header comments for HD, tagged SHAKE, selftest and Windows linking

Question: Should the public headers be corrected where they promise or omit behaviour (HD chaincode output, tag byte semantics, selftest requirement, SECP521R1_STATIC)?

## FND-158262 — secp521r1_hd_xpriv_seckey's comment promises a chaincode output its signature lacks

- Severity: **informational** · Reviews: 3
- Full record: [FND-158262](https://shrincs.review/findings/FND-158262/)

secp521r1_hd.h lines 64-69 say secp521r1_hd_xpriv_seckey extracts the 66-byte secret key and/or 64-byte chaincode, but its signature has only a seckey66 output. No exported HD function returns the chaincode separately; callers use the 146-byte serializer (bytes 16-79) or the public data member.

### What is happening

This documentation mismatch is about the libsecp521r1 library, not the SHRINCS scheme. At commit 5576d1da, the function body (`p521/src/modules/hd/main_impl.h`, lines 257-273) validates the xpriv and copies 66 bytes from offset 80 of its data array. None of the other ten exported functions in that module returns the 64-byte chaincode either: the only exported interface that emits it for an xpriv is the 146-byte private-key serializer, which copies all 146 stored bytes, so a caller reads bytes 16 to 79 of that output. A caller can also read the public `data` array member at offset 16 directly, though the header calls the structure opaque.

### Why it matters

A caller reading the comment expects a chaincode output that does not exist and cannot write code against it. The chaincode is still reachable through the documented 146-byte encoding and the public structure layout, so no secret is lost or exposed; the cost is a misleading API comment about the module's exports.

## FND-251864 — secp521r1_tagged_shake256 header omits tag byte-count and C terminator rule

- Severity: **informational** · Reviews: 5
- Full record: [FND-251864](https://shrincs.review/findings/FND-251864/)

The public comment for secp521r1_tagged_shake256 gives the formula and NULL allowances but not that tag is exactly taglen bytes or that a caller intending a C string literal's contents should exclude its automatic terminator; sizeof on a literal silently yields a different valid digest.

### What is happening

This finding concerns the libsecp521r1 reference library, not SHRINCS itself. The public comment omits that tag is exactly taglen bytes and that a caller intending a C string literal's contents should exclude its automatic terminating NUL when choosing taglen. The implementation forwards taglen unchanged into the length-framed absorb path, which writes F(tag) as U64_BE(taglen) followed by all taglen bytes.

### Why it matters

A caller passing sizeof("t") = 2 instead of its byte count 1 frames U64_BE(2) followed by 0x74 0x00 rather than U64_BE(1) followed by 0x74. For a positive outlen the call returns success and a different valid digest with overwhelming probability, silently diverging from an implementation that excludes the terminator. The only in-tree example (`p521/src/test_verify.c`, line 892) passes an explicit 1 for "t" and checks only the return value, so neither header nor tests state the convention.

## FND-186658 — secp521r1 public header and README do not document selftest-before-static-context

- Severity: **informational** · Reviews: 3
- Full record: [FND-186658](https://shrincs.review/findings/FND-186658/)

No pinned libsecp521r1 README, doc, or header states that users of secp521r1_context_static must call secp521r1_selftest first, although the Bitcoin integration comment says the library asks for this and the vendored header repeats the same gap.

### What is happening

This finding is about libsecp521r1 API documentation, not SHRINCS itself. Neither the external header nor the vendored copy documents the precondition that the consumer comment attributes to the library. A library reader sees bare selftest and static-context declarations with no statement of when one must precede the other, so the contract lives only in the consumer and cannot be checked against the library.

### Why it matters

A program that verifies only with secp521r1_context_static never creates a context; the self-test runs only if it calls secp521r1_selftest itself. Undocumented, that start-up known-answer check is easy to omit for an integrator outside the two pinned consumers.

## FND-125514 — secp521r1.h marks all symbols dllimport on Windows unless SECP521R1_STATIC is set; no document names the macro

- Severity: **informational** · Reviews: 2
- Full record: [FND-125514](https://shrincs.review/findings/FND-125514/)

On Windows, secp521r1.h declares all 98 public functions and data objects dllimport unless the client defines SECP521R1_STATIC. The Makefile builds only a static archive and no P-521 document names the macro, so a plain client fails to link. The bundled libsecp256k1 header documents its equivalent.

### What is happening

This is about the libsecp521r1 P-521 library, not the SHRINCS scheme. The macro a Windows client must define
is named nowhere in the P-521 documentation: not in the README, not in a header comment, not in any other
document. The only library the build produces is static. A Windows program that includes the header and
links the archive therefore fails to link: every function and data object it uses becomes an undefined
`__imp_secp521r1_...` reference. The project's own builds, its Windows CI included, pass it on the command line.

### Why it matters

Not for results: with the macro defined, the same client links and runs. It matters to an integrator on
Windows, whose first build ends in link errors about missing import symbols, with nothing in the
documentation to search for.
