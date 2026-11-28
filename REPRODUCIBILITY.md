# Reproduce the results

1. Run `python3 verification/check.py` to check the submitted payload hash, recover each mex from the recorded openings, and compare the recorded heap answers for every tested target.
2. Run `sh verification/replay.sh` to compile the C++ heap-equality solver, check the complete control on the ten-vertex Petersen graph, and recompute the six odd roots. It needs Python 3, a 64-bit GCC or Clang toolchain with unsigned 128-bit integers, and approximately 1.6 GB of working memory. The largest graph takes minutes on a recent desktop. The program receives graph parameters and a cache size. Expected answers are read by the final comparison.
3. For a direct-mex run compile `c++ -std=c++20 -O3 verification/direct_mex.cpp -o direct_mex` and invoke `./direct_mex 37 26 22` for the largest instance. For the six orders in ascending order the exponents for the connected-state table are 20, 21, 22, 24, 25, 26. Use 22 for the second table. The program prints both opening values and the root.
4. Build the paper with `latexmk -pdf main.tex` in `paper/` using TeX Live with AMS classes and BibTeX. The PDF workflow builds in a clean directory from both source files.

The audit records three implementations using two recurrence strategies. The bundled Python program is an additional implementation for smaller orders. A fresh Python run through n=27 appears in [the log](receipts/python.jsonl). There is no full-game Lean formalization or external peer review.
