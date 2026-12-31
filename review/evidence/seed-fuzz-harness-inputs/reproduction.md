# Reproduction — Make fuzz runs reach Schnorr verify, adaptor preverify, recovery and HD parsers

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/README.md`
- `p521/fuzz/fuzz_p521.c`

## Cited source locations

- `p521/fuzz/fuzz_p521.c:59-307` (`LLVMFuzzerTestOneInput (Schnorr harness at L123-134), standalone runner (L286-307)`) — FND-121906
- `p521/README.md:15-20` (`validation statement naming ASan/UBSan fuzzers`) — FND-121906
- `p521/README.md:83-83` (`make check-fuzz: 4000 inputs across all 8 harnesses`) — FND-121906
- `p521/fuzz/fuzz_p521.c:135-151` (`selector 3: recid from input, parse_compact, recover, convert, normalize, FUZZ_CHECK verify`) — FND-124542
- `p521/fuzz/fuzz_p521.c:284-314` (`the FUZZ_STANDALONE runner: xorshift64 stream, 4000 iterations, buf[0] = iter & 7`) — FND-124542
- `p521/README.md:83-83` (`make check-fuzz described as 4000 inputs across all 8 harnesses`) — FND-124542
- `p521/README.md:15-20` (`validation statement naming ASan/UBSan fuzzers`) — FND-124542
- `p521/fuzz/fuzz_p521.c:153-169` (`selector 4: the extended-key parse and serialize round-trip harness`) — FND-170438
- `p521/src/modules/hd/main_impl.h:81-107` (`p521_hd_validate_xpriv and p521_hd_validate_xpub: the 7-byte header compare, the depth-0 metadata te`) — FND-170438
- `p521/fuzz/fuzz_p521.c:284-315` (`the FUZZ_STANDALONE runner: the xorshift64* stream, 4000 iterations and buf[0] = iter & 7`) — FND-170438
- `p521/README.md:83-83` (`make check-fuzz described as 4000 inputs across all 8 harnesses`) — FND-170438
- `p521/src/modules/hd/main_impl.h:11-23` (`the 146-byte layout comment and the two 7-byte header constants`) — FND-170438

## Suggested fix for FND-121906

Give each harness a seed input that passes its parser (for this one, a valid 66-byte key followed by arbitrary bytes), or have the standalone runner build such inputs. Its all-zero input would already do, but it is only ever sent to the first harness.

## Suggested fix for FND-124542

Reduce the bytes the runner feeds into range: taking them modulo the order, or clearing the top
nine bits, would put every selector-3 input through the parser. A one-input seed corpus would do
the same for the libFuzzer target, which runs with no corpus at all.

## Suggested fix for FND-170438

A seed is needed, and the five-byte prefix the question names is not enough: the compare also
covers the codec byte and the byte saying whether the key is private or public. Writing all seven
header bytes into two long inputs, one of each kind, is the smallest seed that reaches the
decoders. The generator is the only place for it: the binary takes no arguments and the tree holds
no corpus directory.
