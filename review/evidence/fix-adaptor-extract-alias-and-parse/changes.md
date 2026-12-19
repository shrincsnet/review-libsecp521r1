# Changes and sources — Fix adaptor_extract aliasing and validate packed R in adapt/extract

adaptor_extract zeroes adaptor_secret66 before reading its inputs. When the output aliases sig132+66 or presig132+66, the range checks are bypassed and the call returns 1 with a wrong secret. Separately, adaptor_adapt and adaptor_extract copy or compare packed R without parsing it, so malformed R is accepted where preverify and verify reject it.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/modules/schnorrsig/main_impl.h` | adaptor_extract no longer clears the output up front; it reads and range-checks R, s and z first and zeroes the output only on failure paths or via the existing final memczero. | [FND-108449](https://shrincs.review/findings/FND-108449/) · [FND-112572](https://shrincs.review/findings/FND-112572/) |
| `p521/src/modules/schnorrsig/main_impl.h` | adaptor_adapt and adaptor_extract now parse the packed R from presig132 and return 0 with a zeroed output when it is malformed, matching preverify and verify. | [FND-110398](https://shrincs.review/findings/FND-110398/) |