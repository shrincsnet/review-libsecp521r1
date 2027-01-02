# Reproduction — Test that failing adaptor, ellsq and label routines zero the whole output buffer

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/test_verify.c`

## Cited source locations

- `p521/src/modules/schnorrsig/main_impl.h:276-338` (`secp521r1_adaptor_extract: p521_scalar_get_b66(adaptor_secret66, &t) at L330, secp256k1_memczero(ada`) — FND-390456
- `p521/src/modules/silentpayments/main_impl.h:341-377` (`secp521r1_silentpayments_recipient_label_create: shake finish writes label_tweak66 at L362, secp256k`) — FND-390456
- `p521/src/ctime_tests.c:252-268` (`ctime adaptor_extract calls: L256 success, L262 failing call with only CHECK(ret == 0) at L267`) — FND-390456
- `p521/src/ctime_tests.c:505-523` (`ctime bad-key loop: ellsq_create L513 and recipient_label_create L521 failing calls, only CHECK(ret `) — FND-390456
- `p521/src/test_verify.c:250-275` (`adaptor_extract success calls at L257 and L272`) — FND-390456
- `p521/src/test_verify.c:505-512` (`recipient_label_create success call at L510`) — FND-390456
- `p521/src/test_verify.c:630-640` (`ellsq_create success calls at L633 and L637`) — FND-390456
- `p521/src/tests_exhaustive_order_impl.h:345-362` (`adaptor_extract success call at L361`) — FND-390456

## Suggested fix for FND-390456

Add a failing call of each routine that first fills the output with a non-zero marker and then checks every byte is zero: an adaptor_extract call with a mismatched adaptor point, and ellsq_create and recipient_label_create calls with an out-of-range secret key.
