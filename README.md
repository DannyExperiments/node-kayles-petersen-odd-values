# Six odd-order Node-Kayles values on generalized Petersen graphs

[![Repository verification](https://github.com/DannyExperiments/node-kayles-petersen-odd-values/actions/workflows/verify.yml/badge.svg)](https://github.com/DannyExperiments/node-kayles-petersen-odd-values/actions/workflows/verify.yml)
[![Exact verifier replay](https://github.com/DannyExperiments/node-kayles-petersen-odd-values/actions/workflows/replay.yml/badge.svg)](https://github.com/DannyExperiments/node-kayles-petersen-odd-values/actions/workflows/replay.yml)
[![PDF build](https://github.com/DannyExperiments/node-kayles-petersen-odd-values/actions/workflows/pdf.yml/badge.svg)](https://github.com/DannyExperiments/node-kayles-petersen-odd-values/actions/workflows/pdf.yml)
[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24633023.svg)](https://doi.org/10.5281/zenodo.24633023)

For odd orders 27 through 37, the Sprague–Grundy values of normal-play Node-Kayles on GP(n,2) are **1, 0, 0, 1, 0, 0**. These are six finite evaluations extending the documented table for OEIS A316533. The general odd-order problem remains open.

[Read the paper (PDF)](paper/main.pdf) · [TeX source](paper/main.tex) · [Proof and opening values](proof/PROOF.md) · [Priority audit](audits/PRIORITY.md) · [Replay](verification/replay.sh)

![At order 33 the outer opening leaves nimber zero and the inner opening leaves three. Orange marks each selected vertex and its three deleted neighbors.](figures/openings.gif)

In the drawing the upper ring uses nearest neighbors, the lower ring connects vertices two steps apart, and spokes link matching indices. At order 33 the outer opening wins. At order 27 either opening wins.

## Reproduce

Run `sh verification/replay.sh` on a 64-bit system with Python 3 and Clang or GCC supporting unsigned 128-bit integers. It compiles the heap solver, tests 4,096 small positions with heap targets counted separately, and recomputes all six roots. Peak table size is about 1.5 GiB. To compare the recorded logs directly, run `python3 verification/check.py`.

The submitted direct mex logs contain both exact opening values. The fresh heap replay tests precisely those opening equalities needed to determine the six root values. The third implementation and its scope are documented in the independent audit.

[Independent audit](audits/DIRECTOR.md) · [OEIS A316533](https://oeis.org/A316533) · [Brown et al., §6](https://cs.uwaterloo.ca/journals/JIS/VOL23/Wong/wong24.pdf)

[Reproducibility](REPRODUCIBILITY.md) · [Claim scope](CLAIMS_EVIDENCE_MATRIX.md) · [AI disclosure](AI_DISCLOSURE.md) · [Citation](CITATION.cff)
