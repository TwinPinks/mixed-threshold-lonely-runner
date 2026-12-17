# Mixed-Threshold Lonely Runner Bounds for Five and Six Integer Speeds

Preprint by Stepan Chernov, 17 December 2026. Manuscript revision V2.

[Published preprint on Zenodo](https://doi.org/10.5281/zenodo.25338472)

- [Article (PDF)](MLRC.pdf)
- [LaTeX source](source/MLRC.tex) and [build instructions](source/README.md)
- [Verification programs and archived results](reproducibility/README.md)

## Reproduce the computational checks

Run from the root of the repository with Python 3 and a C++17 compiler
supporting unsigned 128-bit integers:

```sh
sh reproducibility/run.sh
```

Set `CXX=clang++` to use Clang. The script runs both enumerators and both
analytic checks, then compares their outputs with the archived results.
The preprint has not been peer reviewed.
