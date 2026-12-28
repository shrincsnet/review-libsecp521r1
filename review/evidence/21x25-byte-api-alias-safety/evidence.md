# Recorded evidence — Make 21x25 field byte parsers and serializer safe when input and output overlap

Question: Should the 21x25 field backend copy its input into local storage before writing output, as the 9x58 backend already does, so aliased pointers cannot corrupt results?

## FND-121322 — 21x25 p521_fe_get_bytes corrupts output when aliased with input

- Severity: **low** · Reviews: 3
- Full record: [FND-121322](https://shrincs.review/findings/FND-121322/)

The 21x25 p521_fe_impl_get_bytes (p521/src/field_21x25_impl.h:200-217) streams bytes to r while still reading a->n, unlike 9x58's local w[9] copy. Aliasing r over a->n corrupts unread limbs, falsifying the all-paths alias-safety claim.

### What is happening

Only the 9x58 backend copies all limbs into a local array before writing output bytes. In the 21x25 backend, byte serialization reads input limbs and writes output bytes inside the same loop. Because the public function does not forbid overlapping pointers and C allows unsigned char pointers to alias any object, passing the input element's limb buffer as the output overwrites unread limbs. For an input representing 2^408, early writes zero out limb 16 before it is read, producing all zeros instead of the true encoding.

### Why it matters

A caller reusing a field element's memory for its serialized bytes on the 21x25 backend will silently get corrupted output, even though the 9x58 backend works. It also invalidates the universal overlap-safety claim for the field API.

## FND-124300 — 21x25 field byte parsers corrupt values when input overlaps destination

- Severity: **low** · Reviews: 2
- Full record: [FND-124300](https://shrincs.review/findings/FND-124300/)

The 21x25 p521_fe_impl_set_bytes_limit and p521_fe_impl_set_bytes_mod (p521/src/field_21x25_impl.h:166-198) write limbs while still reading the 66 input bytes, unlike 9x58's local w[9] copy. With the input at the destination field address, value 1 parses as 2^520+1.

### What is happening

This concerns the libsecp521r1 C field parser, not SHRINCS. On the 21-bit-by-25-bit limb backend, `p521_fe_impl_set_bytes_limit` and `p521_fe_impl_set_bytes_mod` in `p521/src/field_21x25_impl.h` call `p521_fe32_unpack_bytes`, which reads the 66 input bytes from high to low while writing destination limbs from low address upward. The two field functions carry no `restrict` qualifier, and their parameter types permit the 66-byte input to be the bytes of the destination field object. When those overlap, writing early limbs overwrites input bytes not yet read, so a parsed value changes silently.

### Why it matters

On the 21-bit-by-25-bit backend, parsing the 66-byte encoding of 1 with the input located at the destination field address returns 1 but stores 2^520 + 1; the 9x58 backend stores 1. A caller that parses a serialized field element in place, as the separated test-vector arrays never exercise, gets a different field value with no error. Current in-tree callers pass separate storage, so normal internal use is unaffected.
