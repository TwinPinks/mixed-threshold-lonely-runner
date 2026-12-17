# MLRC computational replay — 2026-12-17
Reserved DOI: 10.5281/zenodo.25338472 (not published).
GCC 14.2.0, Python 3.13.5. All three original V64 programs executed successfully. Outputs byte-identical to saved V64 outputs. All 28 prime rows and totals cross-checked: cover4=0, cover5=1856, normalized bad8=58, raw bad8=232, lifts16=3712/14848, bad16=0.
Reproduce with g++ -O3 -std=c++17 verify.cpp -o verify; ./verify; g++ -O3 -std=c++17 verify_independent.cpp -o verify_independent; ./verify_independent; python3 verify_analytic.py.
This replay verifies computational outputs, not the full analytical proof or novelty. Not a final publication package.
