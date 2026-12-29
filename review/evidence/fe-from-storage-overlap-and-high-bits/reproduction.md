# Reproduction — Make p521_fe_from_storage safe for overlapping inputs and test high-bit masking

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field.h`
- `p521/src/field_21x25_impl.h`
- `p521/src/field_9x58_impl.h`
- `p521/src/tests.c`

## Cited source locations

- `p521/src/field_21x25_impl.h:274-310` (`p521_fe_impl_to_storage, p521_fe_impl_from_storage`) — FND-157035
- `p521/src/field_9x58_impl.h:220-242` (`p521_fe_unpack_words, p521_fe_pack_words`) — FND-157035
- `p521/src/field_9x58_impl.h:351-357` (`p521_fe_impl_to_storage, p521_fe_impl_from_storage`) — FND-157035
- `p521/src/field.h:117-118` (`p521_fe_to_storage, p521_fe_from_storage declarations`) — FND-157035
- `p521/src/field_21x25.h:16-23` (`p521_fe and p521_fe_storage 21x25 layouts`) — FND-157035
- `p521/src/field_9x58.h:16-23` (`p521_fe and p521_fe_storage 9x58 layouts`) — FND-157035
- `p521/src/field_impl.h:290-303` (`p521_fe_to_storage, p521_fe_from_storage wrappers`) — FND-157035
- `p521/src/tests.c:165-179` (`storage roundtrip test with distinct sa and a objects`) — FND-157035
- `p521/src/group_impl.h:835-851` (`p521_ge_impl_to_storage, p521_ge_impl_from_storage callers`) — FND-157035
- `p521/src/field_21x25_impl.h:294-310` (`p521_fe_impl_from_storage: L309 r->n[20] = (uint32_t)(acc & P521_FE_TOPM)`) — FND-172758
- `p521/src/tests.c:164-180` (`the only p521_fe_storage test: random_fe round-trip and storage_cmov`) — FND-172758
- `p521/src/tests.c:20-26` (`random_fe: bin[0] &= 0x01, loops until p521_fe_set_bytes_limit accepts`) — FND-172758
- `p521/src/field_21x25_impl.h:16-29` (`p521_fe_impl_verify checks d[20] <= P521_FE_TOPM*m after the mask`) — FND-172758
- `p521/src/field_impl.h:297-303` (`p521_fe_from_storage wrapper sets magnitude 1 and normalized 1 then verifies`) — FND-172758
- `p521/src/field_21x25_impl.h:274-292` (`p521_fe_impl_to_storage emits word 16 from the top limb, value <= 0x1ff`) — FND-172758
- `p521/src/field_21x25.h:12-14` (`P521_FE_M 0x01ffffff, P521_FE_TOPM 0x001fffff`) — FND-172758

## Suggested fix for FND-157035

Decode the storage words into local words before writing limbs, or add `restrict` / a documented non-overlap rule to both declarations.

## Suggested fix for FND-172758

Add a test that sets bits 9..31 of storage word 16 on a serialized field element, loads it, and asserts the round-trip value is unchanged; do the same for the 9x58 layout.
