# Analytical audit — 17 December 2026

Scope: original PROOF.md (6 December), re-audit (15 December), computational replay archive (17 December), and manuscript revision. This is an internal AI-assisted review, not a referee report.

| Link in argument | Result and reason |
|---|---|
| Primitive reduction | PASS: maximum unchanged by common integer scaling and signs. Distinct absolute values retained after reduction. |
| Fourier overlap identity | PASS: matching frequencies B*j and -A*j; zero coefficient product 1/8; absolute bound 1/(4AB). Exact cell partition confirms 19 reduced ratios with AB<10. |
| Four-speed margin | PASS: nonexceptional case free measure at least 1/60; threshold increment removes at most 8 eta. Exceptional case (6,18,9,1) times a common rational factor, t rescales. Compactness supplies endpoints. |
| Coalescence | PASS: rational coordinate-free hyperplane, two nonproportional forms merge up to sign; class merging cannot split an old class. Stronger threshold remains in its class. Established lemma, not novel. |
| Lattice projection | PASS: primitivity in the saturated integer lattice allows extending v to a basis. Remaining projected basis is linearly independent in F. |
| Lift of dual relation | PASS: saturation implies a direct integer summand, allowing an integral functional on Gamma to extend to Z^n. Orthogonal projection recovers the shortest dual vector; new relation independent of W. |
| Covering radius | PASS: norm of displacement controls every folded distance. Hypothetical counterexample forces radius strictly greater than rho_j-epsilon; transference gives the next orthogonal component bound. |
| Determinant | PASS: basis of kernel plus integer z with z·v=1 is unimodular; height of z is 1/||v||; the independent relations span a sublattice of index at least one. |
| No circular dependence | PASS: margins j<=4 imply five-speed result; only then use five-speed margin in six-speed bound. |
| Prime divisibility | PASS: B5<127^3 and B6<127^5; pigeonhole counts 10<11 and 24<28. Odd-p slack at least 1/(8p) for Theorem A. |
| Prime code completeness | PASS: normalize distinguished residue by unit; signs, permutations and half-grid preserve witnesses. All 4-subsets tested; any cover with fewer extends. All 5-subsets tested. |
| Composite lifting | PASS: CRT normalization unit can be 1 mod 16; each retained mod-p representative covers every mod-8 lift. Some odd coordinate necessary for primitive tuple. Some zero mod 8 necessary for a failed lift. Odd-unit reduction preserves mod-16 witnesses. |
| Final scan | PASS: each mod-8 class has 64 extensions mod 16, exact integer non-strict thresholds. Both archived tables have zero residual failures and agree per prime. |
| Sharpness | PASS: exact cell partition and explicit interval intersection confirm exactly 3/8 and 5/8 modulo one. |

New work: verified original ZIP hashes, inspected all three source programs and output tables, reran Python verifier and a separately written cell-partition check with exact rational arithmetic; matched all 28 prime rows. Full C++ sweep was not rerun this iteration (the 17 Dec replay is preserved unchanged). The manuscript makes the proof chain explicit.

Literature: Jensen (mixed thresholds and pair integral), Yi et al. (coordinate coalescence), Banaszczyk (dual-covering-radius bound), Allikvere (prime and binary-lift strategy), and Beck–Everett (short relations with varying thresholds) are cited. Jensen/Yi/Allikvere primary HTML and Banaszczyk publication metadata were accessed. Beck–Everett full text v3 was not accessible this turn; abstract confirms scope but not every possible implication. Priority not certified. No external referee or proof-assistant verification.

Editorial decision: use a neutral six-speed title, Stepan Chernov as proposed author, explicit AI-assisted research statement, and no claim of general LRC or priority. Author, title and disclosure remain subject to author approval. No upload or publication undertaken.
