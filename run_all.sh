#!/bin/sh
# Smoke-test the search program on a scratch file, then verify all witnesses.
set -e
cd "$(dirname "$0")"
g++ -O2 -std=c++17 -o search search.cpp
rm -f /tmp/witnesses_smoke.tsv
./search 424242 20000 /tmp/witnesses_smoke.tsv
python3 verify.py /tmp/witnesses_smoke.tsv
python3 verify.py witnesses.tsv
python3 test_verify.py
