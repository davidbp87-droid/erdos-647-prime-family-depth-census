# Erdős #647 — depth census in a prime-form family (finite partial)

Signed: David Balsa <davidbp87@gmail.com>. Consent to publication: yes.
AI disclosure: Muse (Meta) Spark 1.3. David authorised this work but did
not personally check the mathematics. No peer review.

## Bottom line

This is a **finite partial result on a prize problem**, not a solution.
Erdős #647 (Erdős–Selfridge; £25 offered in 1992, shown as $44 on
erdosproblems.com) asks whether some `n > 24` satisfies
`max_{m<n} (m + tau(m)) <= n + 2`, equivalently `tau(n-j) <= j+2` for all
`1 <= j < n`. It remains open; nothing here is prize-eligible, extends the
exclusion frontier (others report exclusions to about `2 x 10^23`), or
proves infinitely many window examples.

## Definition and exact claim

For `n > 24`, the **depth** `D(n)` is the largest `k` such that
`tau(n-j) <= j+2` for all `1 <= j <= k` (the initial-window length; this is
the `D(n)` of Idén's depth-record table).

We census exactly the restricted prime-form family

```
n = 360360 t,   1 <= t <= 10^10,
a t - 1 prime for every a in {30030, 60060, 90090, 120120, 180180, 360360}.
```

These six forms are the prime cofactors forced at rows
`j = 12, 6, 4, 3, 2, 1` respectively for a multiple of 360360
(e.g. `(n-12)/12 = 30030 t - 1`, `n-1 = 360360 t - 1`).

**Result (2026-12-28).** There are exactly **106,327** such `t`, with depth
distribution

| D | 4 | 6 | 7 | 8 | 9 | 10 | 12 | 13 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| count | 92,007 | 8,237 | 5,497 | 515 | 61 | 8 | 1 | 1 |

In particular, in this family and range there is **no depth 11 and no
depth >= 14**; the unique depth-13 member is Alexeev's previously known
near-witness `n = 604,517,614,941,240` (`t = 1,677,538,059`, first
violation at `j = 14`, `tau(n-14) = 192 > 16`), and the unique depth-12
member is `n = 616,625,010,041,040` (`t = 1,711,136,114`, first violation
`tau(n-13) = 16 > 15`). All 586 members with `D >= 8`, with their tau
profiles through the first violation, are in `data.json`.

Scope limits, explicitly: this is **only** the family above. It does not
classify depths of general `n`, does not find a depth-14 example, and does
not exclude one outside the family/range.

## Prior work and novelty check (2026-12-28)

- Idén (Zenodo 10.5281/zenodo.21134668, 2026-07-02): depth records
  D=8 at 10,780,560; D=9 at 629,992,440; D=10 at 17,565,886,800;
  D=11 at 165,332,548,080 (to `10^12`), and Alexeev's D=13 near-witness
  above. Our D=13 member is that known example, not a new record.
- Exclusion frontier and prime-form families/centres: Hughes; Ruiz Hortal
  survey (Zenodo 10.5281/zenodo.25426990, 2026-12-19; v2 25686655,
  2026-12-27); EPAD #647 PARTIAL submissions Dec 2026 (exclusions to
  `2 x 10^23`).
- Checked before computing and again before publishing: OEIS A062249,
  A087280, A400986 (entries, Links and b-files read directly; A087280
  b-file is just 5, 8, 10, 12, 24; A400986 b-file to n=10000); OEIS
  sequence search for `92007,8237,5497,515,61` (no results); Zenodo and
  DataCite API queries for Erdős 647 depth (DataCite: 0 for the depth
  query; Zenodo hits are the items above); EPAD #647 submissions;
  teorth/erdosproblems issues mentioning 647 (5, all closed, none a depth
  census). No earlier census of this family/range was found. A negative
  search is **not** proof of priority.

## Method and verification

- `census.c`: segmented sieve over `t` (primes `<= 1000` marking the
  forbidden residue of each form `a t - 1`), deterministic Miller–Rabin
  (first 12 prime bases, valid far beyond the range) for survivors, exact
  `tau` by Pollard-rho factorisation. Stop condition: fixed bound
  `t <= 10^10`, run in five chunks with `nice -n 10` (`run.sh`).
- Adversarial second implementation: same census re-run for `t <= 2x10^9`
  with sieve primes `<= 10000`, block size 5x10^6 and reversed form order;
  identical distribution (28,494 candidates) and identical D>=8 list.
- `verify.py`: independent Python factorisation verifier; checks every
  listed D>=8 row (prime forms, tau profile, depth), the distribution
  sum, and negative controls (Alexeev depth is 13 not 14; altered
  candidate count is rejected).
- Clean-copy test: package copied to a fresh directory, documented
  commands re-run on a smaller bound and `verify.py` passed; hashes in
  `SHA256SUMS`.

## Files

`README.md`, `SUBMISSION.md`, `data.json`, `census.c`, `verify.py`,
`run.sh`, `SHA256SUMS`.
