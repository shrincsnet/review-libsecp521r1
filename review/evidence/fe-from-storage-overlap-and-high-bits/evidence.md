# Recorded evidence — Make p521_fe_from_storage safe for overlapping inputs and test high-bit masking

Question: Should p521_fe_from_storage read all storage words before writing limbs (or document non-overlap), and should tests cover storage words with bits above bit 520 set?

## FND-157035 — p521_fe_from_storage corrupts values when the storage and field objects overlap

- Severity: **low** · Reviews: 3
- Full record: [FND-157035](https://shrincs.review/findings/FND-157035/)

At 5576d1da, p521_fe_impl_from_storage (21x25 field_21x25_impl.h L294-310; 9x58 field_9x58_impl.h L220-230, L355-357) writes limbs while reading storage, so an overlapping p521_fe_storage is clobbered: 2^520 decodes as 0 on 21x25, p-2 and Gx change on both. to_storage is safe only at equality.

### What is happening

Both converters write output words while still reading input words. In 21x25 `p521_fe_impl_from_storage` (`field_21x25_impl.h` L294-310), iteration 4 writes `r->n[4]` without a read, then iteration 5 reads `a->n[4]`; with both objects at one address that read returns the written limb. In 9x58 `p521_fe_unpack_words` (`field_9x58_impl.h` L220-230) writes `d[0]` then reads `w[0]` for `d[1]`. `to_storage` is safe only at exact equality: its writes trail its reads, but a two-word shift corrupts unread limbs.

### Why it matters

At exact address, `from_storage` of 2^520 returns 0 on 21x25; p-2 and Gx change on both backends, and the result is still a valid normalized element. In-tree callers (`tests.c` L172-178; `group_impl.h` L840-850) use separate objects, so normal use is unaffected; a caller sharing one buffer for both views gets a wrong value with no error. It is the same defect class as the earlier accepted finding on the 21x25 byte parsers, now also on 9x58.

## FND-172758 — No pinned test loads a 21x25 p521_fe_storage with bits above bit 520 set

- Severity: **informational** · Reviews: 3
- Full record: [FND-172758](https://shrincs.review/findings/FND-172758/)

The 21x25 loader masks storage word 16 with P521_FE_TOPM at field_21x25_impl.h:309, yet no pinned test feeds it a word with bits 9..31 set: tests.c:164-180 only round-trips canonical random_fe storages. GRV-078079 recorded the 9x58-side gap only.

### What is happening

This finding is about the pinned tests, not the arithmetic. No pinned test loads a storage with those high bits set: the only storage test round-trips canonical values.

### Why it matters

Removing the mask at line 309 would leave a release build of the suite green and abort only in a debug build, on an input no test builds. The mask is the only code that makes a corrupted 21x25 storage benign, and it is unexercised.
