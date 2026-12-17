#!/bin/sh
set -eu
cd "$(dirname "$0")"
CXX=${CXX:-g++}
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
sha256sum -c SHA256SUMS
"$CXX" -O3 -std=c++17 verify.cpp -o "$tmp/verify"
"$tmp/verify" > "$tmp/results.csv"
diff -u results.csv "$tmp/results.csv"
"$CXX" -O3 -std=c++17 verify_independent.cpp -o "$tmp/verify_independent"
"$tmp/verify_independent" > "$tmp/independent_results.csv"
diff -u independent_results.csv "$tmp/independent_results.csv"
python3 verify_analytic.py > "$tmp/analytic_results.txt"
diff -u analytic_results.txt "$tmp/analytic_results.txt"
python3 check_analytic_cells.py > "$tmp/analytic_cells_results.txt"
diff -u analytic_cells_results.txt "$tmp/analytic_cells_results.txt"
printf '%s\n' 'All archived outputs reproduced.'
