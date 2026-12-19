# Recorded evidence — Add missing scalar_impl.h include to ecmult_gen_compute_table_impl.h

Question: Should ecmult_gen_compute_table_impl.h include scalar_impl.h so it compiles standalone?

## FND-113631 — ecmult_gen_compute_table_impl.h omits its scalar header include

- Severity: **low** · Reviews: 2
- Full record: [FND-113631](https://shrincs.review/findings/FND-113631/)

p521/src/ecmult_gen_compute_table_impl.h uses p521_scalar, p521_scalar_one, p521_scalar_half and p521_scalar_get_bits_var at lines 34-39 but includes only ecmult_gen_compute_table.h, group_impl.h, field_impl.h and util.h; standalone compilation fails with unknown p521_scalar. In-tree users mask it.

### What is happening

This is about an internal libsecp521r1 helper header, not the SHRINCS scheme itself. None of the four included headers declares `p521_scalar`, `p521_scalar_one`, `p521_scalar_half` or `p521_scalar_get_bits_var`: `ecmult_gen_compute_table.h` includes only `group.h`; `group.h` includes `field.h`; `field_impl.h` and `util.h` have no scalar declarations; those live in `scalar.h`/`scalar_impl.h`. Compiling a translation unit that includes it before `scalar_impl.h` fails with unknown type name `p521_scalar` and implicit declarations. Both in-tree users mask the omission: `precompute_ecmult_gen.c` includes `scalar_impl.h` first, and `tests_exhaustive_order_impl.h` includes `p521_impl.h` (which includes `scalar_impl.h`) first.

### Why it matters

Yes, as a low-severity dependency defect: the header is not self-contained, so a new translation unit or different include order fails to compile. Existing builds and consensus arithmetic are unchanged because both current inclusion sites supply `scalar_impl.h` earlier. The include guard name itself follows the project pattern (`P521_` + upper path + `_IMPL_H`).
