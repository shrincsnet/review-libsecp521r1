# Recorded evidence — Make reference.py check_all robust under python3 -O

Question: Should reference.py check_all stop relying on bare assert so it cannot report success under python3 -O?

## FND-389147 — reference.py check_all reports every vector MATCH and exits 0 under python3 -O, even for a broken reference

- Severity: **low** · Reviews: 3
- Full record: [FND-389147](https://shrincs.review/findings/FND-389147/)

check_all() in p521/tools/reference.py checks the curve and all Roasbeef packed66 vectors only with bare assert. Under python3 -O or PYTHONOPTIMIZE=1 all 28 checks vanish: a mutated reference or corrupted vectors still print ALL ... MATCH and exit 0.

### What is happening

Every check in check_all (28 of them, L373-486) is a bare assert; there is no raise or exit code. Python removes asserts under -O, so check_all then only computes values and prints the MATCH line. A run with the challenge inputs swapped at L197, or with a changed vector, prints MATCH and exits 0.

### Why it matters

reference.py is the repository's independent oracle: check_repro.sh step 2 runs it, and gen_curve.py, gen_testdata.py and gen_exhaustive_groups.py import it. Run optimised, a broken reference gets a false 'verified'. Altered vector files are still caught by check_repro.sh step 1 (sha256sum -c), but not in a direct run of reference.py.
