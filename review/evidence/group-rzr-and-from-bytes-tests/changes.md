# Changes and sources — Test rzr handling and p521_ge_from_bytes failure behaviour in group tests

Assert rzr is zero after P + (-P), call p521_gej_add_var with non-NULL rzr across all branches, and document the rzr contract in group.h. For p521_ge_from_bytes(_ext), start from a non-infinity point, check it is reset to canonical infinity on failure, and add y=p and y>=2^521 rejection cases.

| File | Reason | Findings |
| --- | --- | --- |
| `p521/src/tests.c` | Asserts rzr == 0 on P + (-P), tests add_var and add_ge_var with non-NULL rzr on the generic, doubling, inverse and b-at-infinity branches. | [FND-249651](https://shrincs.review/findings/FND-249651/) |
| `p521/src/tests.c` | Negative from_bytes tests now start from a non-infinity point, check the infinity reset and zeroed coordinates, and add y = p and y >= 2^521 inputs. | [FND-256332](https://shrincs.review/findings/FND-256332/) |
| `p521/src/group.h` | Documents the rzr output contract for the _var group operations. | [FND-249651](https://shrincs.review/findings/FND-249651/) |