# Mixed-Threshold Lonely Runner Bounds for Five and Six Integer Speeds
Stepan Chernov — 17 December 2026. Preprint, not peer reviewed.

## Reproduction files
- verify.cpp: primary exhaustive verifier.
- verify_independent.cpp: alternate enumeration, not independently authored.
- verify_analytic.py: rational interval computations and analytic constants.
- results.csv, independent_results.csv, analytic_results.txt: original replay outputs.
- check_analytic_cells.py and analytic_cells_results.txt: supplementary exact checks.
- AUDIT.md and ANALYTICAL_AUDIT_2026-12-17.md: preserved earlier internal research records.
- SHA256SUMS: preserved manifest of original replay files.
- MANIFEST.sha256: archive-wide manifest, excluding itself.

The full replay on 17 December 2026 used GCC 14.2.0 and Python 3.13.5;
all three original outputs matched the archive byte for byte. The current
editorial revision preserves the computation sources and results unchanged.

## Run
Extract this archive into a directory, then run in that directory:
```sh
sha256sum -c MANIFEST.sha256
sh run.sh
```
Requires Python 3, a C++17 compiler supporting unsigned 128-bit integers
(GCC or Clang), and a POSIX shell. Override the compiler with CXX=clang++.
The script compiles into a fresh temporary directory and compares output to
the saved logs. Full exhaustive C++ calculations may take time depending on hardware.

The original replay and subsequent exact-cell check support the finite
certificates; they do not represent external peer review or formal proof-assistant
verification. The title change and manuscript restructuring did not alter the
mathematical assumptions, thresholds, prime list, or original computation.
