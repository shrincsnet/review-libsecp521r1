# Changes and sources — Make p521_fe_from_storage safe for overlapping inputs and test high-bit masking

p521_fe_impl_from_storage writes limbs while still reading the storage words, so an overlapping storage object is corrupted (for example 2^520 decodes as 0 on 21x25). Separately, no test loads a storage word 16 with bits 9..31 set, so the P521_FE_TOPM mask in the loader is unverified. This PR fixes the aliasing hazard and adds the missing tests for both field layouts.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/field_21x25_impl.h` | Copy the 17 storage words into a local buffer before writing limbs so an overlapping storage object is not clobbered mid-decode. | [FND-157035](https://shrincs.review/findings/FND-157035/) |
| `p521/src/field_9x58_impl.h` | Copy the storage words into a local buffer before unpacking so the output limbs cannot overwrite words still to be read. | [FND-157035](https://shrincs.review/findings/FND-157035/) |
| `p521/src/field.h` | Document that the storage argument of from_storage may overlap the output and that bits above bit 520 are ignored. | [FND-157035](https://shrincs.review/findings/FND-157035/) · [FND-172758](https://shrincs.review/findings/FND-172758/) |
| `p521/src/tests.c` | Add tests that decode from storage overlapping the field object (2^520, p-2, random values) and from storage with bits above bit 520 set, checking the decoded value is unchanged. | [FND-157035](https://shrincs.review/findings/FND-157035/) · [FND-172758](https://shrincs.review/findings/FND-172758/) |