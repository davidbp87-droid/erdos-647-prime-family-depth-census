#!/bin/sh
# Reproduce the census (stop condition: fixed bound T_MAX, default 10^10).
# Four independent chunks; each is nice -n 10.  Set T_MAX=2000000000 for a
# single-chunk check of the first fifth of the range.
set -e
T_MAX=${T_MAX:-10000000000}
cc -O3 -o census census.c
if [ "$T_MAX" = "10000000000" ]; then
  nice -n 10 ./census 2000000000 1 > chunk0.out 2>chunk0.err &
  nice -n 10 ./census 4000000000 2000000001 > chunk1.out 2>chunk1.err &
  nice -n 10 ./census 6000000000 4000000001 > chunk2.out 2>chunk2.err &
  nice -n 10 ./census 8000000000 6000000001 > chunk3.out 2>chunk3.err &
  nice -n 10 ./census 10000000000 8000000001 > chunk4.out 2>chunk4.err &
  wait
  cat chunk0.out chunk1.out chunk2.out chunk3.out chunk4.out
else
  nice -n 10 ./census "$T_MAX" 1
fi
python3 verify.py data.json
