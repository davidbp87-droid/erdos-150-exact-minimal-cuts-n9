#!/bin/sh
# Reproduce Erdős #150 exact c(n) table (n<=9 by default; ./run.sh 10 for the long n=10 run)
set -e
cd "$(dirname "$0")"
MAXN="${1:-9}"
gcc -O3 -o gen gen.c
gcc -O3 -o brute_labeled brute_labeled.c
nice -n 10 ./gen "$MAXN" | tee "gen${MAXN}.log"
for n in 2 3 4 5 6 7; do nice -n 10 ./brute_labeled "$n"; done
python3 verify.py
