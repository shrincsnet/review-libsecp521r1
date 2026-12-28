# Reproduction — Make 21x25 field byte parsers and serializer safe when input and output overlap

Pinned source commit: `5576d1da62415864b2046e0e208ad63f89d95258` (`rbitcoin-org/libsecp521r1`).

## Files changed

- `p521/src/field_21x25_impl.h`

## Cited source locations

- `p521/src/field_9x58_impl.h:274-284` (`field_9x58_impl.h`) — FND-121322
- `p521/src/field_21x25_impl.h:200-217` (`field_21x25_impl.h`) — FND-121322
- `p521/src/field.h:94-96` (`field.h`) — FND-121322
- `p521/src/field_21x25.h:16-19` (`field_21x25.h`) — FND-121322
- `p521/src/field_9x58_impl.h:244-272` (`p521_bytes_to_words, p521_fe_impl_set_bytes_mod, p521_fe_impl_set_bytes_limit`) — FND-124300
- `p521/src/field_21x25_impl.h:166-198` (`p521_fe32_unpack_bytes, p521_fe_impl_set_bytes_mod, p521_fe_impl_set_bytes_limit`) — FND-124300
- `p521/src/field.h:94-96` (`p521_fe_set_bytes_mod, p521_fe_set_bytes_limit, p521_fe_get_bytes declarations`) — FND-124300
- `p521/src/field_21x25.h:16-19` (`p521_fe 21x25 limb array`) — FND-124300
- `p521/src/testdata/secp521r1.h:5-7` (`p521_fe_vec separate 66-byte input and output arrays`) — FND-124300

## Suggested fix for FND-121322

Buffer the 21x25 limbs or serialized bytes in local storage before writing to the output pointer, or document and enforce non-overlapping pointers via restrict in the field API.

## Suggested fix for FND-124300

Copy the 66 input bytes into a local array before writing destination limbs in the 21x25 parser, as the 9x58 parser already does with `w[9]`, or state and enforce a non-overlap requirement on the field byte API.
