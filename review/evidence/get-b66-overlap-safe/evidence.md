# Recorded evidence — Make p521_scalar_get_b66 safe when the output buffer overlaps the scalar

Question: Should p521_scalar_get_b66 serialize into a local buffer so an output that overlaps the scalar object cannot corrupt the scalar or the result?

## FND-159872 — p521_scalar_get_b66 corrupts the scalar and emits wrong bytes when bin overlaps the scalar object

- Severity: **low** · Reviews: 2
- Full record: [FND-159872](https://shrincs.review/findings/FND-159872/)

p521_scalar_get_b66 writes bin[0..1] from d[8] before its loop serializes d[0..7]. If bin points inside the 72-byte scalar object a, those writes overwrite low bits of d[0] and later writes hit limbs before they are read, so a is corrupted and the output is wrong (all zero for scalar 1).

### What is happening

`p521_scalar_get_b66` (`p521/src/scalar_impl.h` L242-250) writes `bin[0]` and `bin[1]` from `a->d[8]` at L245-246, then loops over `a->d[0]` through `a->d[7]` and writes eight 64-bit big-endian words at offsets 58, 50, 42, 34, 26, 18, 10 and 2. If `bin` points inside the 72-byte scalar object, for example `bin = (unsigned char *)a`, those first writes overwrite bytes of `a->d[0]` before the loop reads it, and the early loop stores overwrite limbs that later iterations still need.

For `a = scalar 1`, L245-246 set bytes 0 and 1 to zero, clearing `d[0]` before it is read, and the loop then emits all-zero bytes instead of the 66-byte big-endian encoding ending in `0x01`. The scalar object is itself modified.

### Why it matters

Disjoint calls are correct. A caller must pass an output pointer inside the 72-byte scalar object, a layout the declaration neither forbids nor documents. In that layout the helper silently corrupts the scalar and returns bytes that are not its serialization, the same wrong-value overlap class accepted at low severity for `p521_fe_from_storage` and `p521_fe_impl_cmov`. No memory outside the object is touched.
